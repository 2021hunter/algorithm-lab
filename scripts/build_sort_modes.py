"""Generate paired, instrumented Wasm and standalone programs from the same functions."""
import argparse
import base64
import json
from pathlib import Path
import re
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
MODES = {
    'merge': ('merge', 'MergeSort(A, n);'),
    'hole': ('choose hole recurse', 'QuickSort(A, 0, n - 1, MODE);'),
    'exchange': ('choose exchange recurse', 'QuickSort(A, 0, n - 1, MODE);'),
    'shell': ('shell', 'ShellSort(A, n, gaps, COUNT);'),
    'insert': ('build insert', 'n = HeapInsert(A, n, VALUE, MODE);'),
    'delete': ('build delete', 'n = DeleteTop(A, n, MODE);'),
}


def instrument(body):
    core, observed, events = [], [], []
    for line in body.splitlines():
        text, marker, hook = line.partition(' // ')
        if not marker or not hook.startswith(('^', '>')):
            core.append(line)
            observed.append(line)
            continue
        core.append(text)
        tag, *args = hook[1:].split()
        call = f"report({len(events)}, {len(core)}, " + ', '.join(args + ['0'] * (7-len(args))) + ');'
        events.append([tag, args])
        observed.extend([call, text] if hook.startswith('^') else [text, call])
    return '\n'.join(core), '\n'.join(observed), events


def cpp_view(text):
    # Keep row numbers identical across languages for each event.
    for decl in ('int mid', 'int first', 'int dk', 'ElemType pivot'):
        text = text.replace(decl + ' = ', 'const auto ' + decl.split()[-1] + ' = ')
    return (text.replace('#include <stdio.h>', '#include <iostream>\n#include <iomanip>')
                .replace('typedef double ElemType;', 'using ElemType = double;')
                .replace('printf("%.15g ", A[i]);', "std::cout << std::setprecision(15) << A[i] << ' ';"))


def build(name, parts, call, linker, sections):
    one = name in ('shell', 'insert', 'delete')
    start = int(one)
    core, observed, events = instrument('\n\n'.join(sections[k] for k in parts.split()))
    setup = 'BuildHeap(A, n, MODE);\n    ' if name in ('insert', 'delete') else ''
    action = setup + call
    template = f'''#include <stdio.h>
typedef double ElemType;

{core}

int main(void) {{
    ElemType A[65] = {{{'0, ' if one else ''}INPUT}};
    int n = LENGTH;
    {'const int gaps[] = {GAPS};' if name == 'shell' else ''}
    {action}
    for (int i = {start}; i < n + {start}; ++i)
        printf("%.15g ", A[i]);
    return 0;
}}
'''.replace('\n    \n', '\n')
    invoke = action.replace('MODE', 'mode').replace('COUNT', 'mode').replace('VALUE', 'value')
    source = f'''typedef double ElemType;
extern void report(int,int,double,double,double,double,double,double,double);
static ElemType A[65];
int gaps[64];
ElemType *address(void) {{ return A + {start}; }}
int *increments(void) {{ return gaps; }}
{observed}
int run(int n, int mode, double value) {{
    (void)mode;
    (void)value;
    {invoke}
    return n;
}}
'''
    binaries = {}
    for lang in ('c', 'cpp'):
        cpp = lang == 'cpp'
        code = 'extern "C" {\n' + cpp_view(source) + '\n}' if cpp else source
        with tempfile.TemporaryDirectory() as temp:
            obj, wasm = Path(temp)/'sort.o', Path(temp)/'sort.wasm'
            subprocess.run(['clang++' if cpp else 'clang', '--target=wasm32-unknown-unknown',
                            '-std=c++17' if cpp else '-std=c11', '-x', 'c++' if cpp else 'c',
                            '-Wall', '-Wextra', '-Werror', '-O2', '-fno-builtin', '-fno-stack-protector',
                            '-c', '-', '-o', obj], input=code, text=True, check=True)
            subprocess.run([linker, '--no-entry', '--allow-undefined', '--strip-all',
                            '--export=address', '--export=increments', '--export=run',
                            obj, '-o', wasm], check=True)
            binaries[lang] = base64.b64encode(wasm.read_bytes()).decode()
    return dict(code={'c': template, 'cpp': cpp_view(template)},
                core={'c': core, 'cpp': cpp_view(core)}, events=events, binary=binaries)


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--linker', default='wasm-ld')
    args = parser.parse_args()
    blocks = re.split(r'^// @(\w+)\n', Path(__file__).with_name('sort_modes.c.in').read_text(), flags=re.M)
    sections = dict(zip(blocks[1::2], (b.strip() for b in blocks[2::2])))
    modes = {k: build(k, *v, args.linker, sections) for k, v in MODES.items()}
    page = ROOT/'index.html'
    html = page.read_text()
    line = 'const sortModes=' + json.dumps(modes, ensure_ascii=False) + ';'
    html, count = re.subn('^const sortModes=.*;$', lambda _: line, html, flags=re.M)
    assert count == 1
    page.write_text(html)
