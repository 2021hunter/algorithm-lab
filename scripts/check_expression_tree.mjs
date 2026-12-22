// Run the embedded Wasm with the same input and snapshot adapters as the page.
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import {runInNewContext} from 'node:vm';

const page=readFileSync(new URL('../index.html',import.meta.url),'utf8');
function part(start,end){
 const i=page.indexOf(start),j=page.indexOf(end,i);
 assert(i>=0&&j>i,start);
 return page.slice(i,j);
}
const {expressionLesson,practiceCodes}=runInNewContext([
 part('const entities=', 'const theme='),
 part('const practiceCodes=', '// 每个模式独立保存'),
 part('function stackInput(', 'function stackLesson('),
 part('const exprNames=', 'function renderConversion('),
 '({expressionLesson,practiceCodes})'
].join('\n'),{atob});
let cases=0,frames=0;
const compact=s=>s.replace(/\s+/g,'');
function check(forms){
 for(let from=0;from<3;from++)for(let to=0;to<3;to++){
  if(from===to)continue;
  const g=expressionLesson(forms[from],from*3+to);
  cases++;
  const [build,walk]=g.rounds;
  assert.equal(g.rounds.length,2);
  assert.equal(build.start,0);
  assert.equal(build.stop,walk.start);
  assert.equal(walk.stop,g.steps.length);
  assert.equal(g.steps[build.stop-1].tag,'exRoot');
  assert.equal(g.steps.at(-1).done,true);
  assert.equal(compact(g.steps.at(-1).output.join(' ')),compact(forms[to]));
  for(const [i,s] of g.steps.entries()){
   frames++;
   assert(s.label&&s.type&&s.why,s.tag);
   assert.equal(!!s.codeKey,i>=walk.start);
   const view=practiceCodes[s.codeKey||'exprBuild'];
   for(const src of [view.code,view.cpp])assert(src.split('\n')[s.line-1]?.trim(),s.tag);
   assert.equal(s.built,i<walk.start?g.steps.slice(0,i+1).filter(x=>['exLeaf','exMerge','exReduce'].includes(x.tag)).length:g.expression.length);
   if(i<walk.start)assert.equal(s.output.length,0);
  }
  assert.equal(new Set(g.expression.map(v=>v.at)).size,g.expression.length);
  for(const v of g.expression){
   const s=g.steps[v.at];
   assert.equal(s.emitted,v.id);
   assert.equal(s.output.at(-1),v.text);
   assert.equal(s.i,v.source);
   assert.equal(s.output.length,v.rank);
  }
 }
}
check(['+ A / * B - C D E','A+B*(C-D)/E','A B C D - * E / +']);
check(['- A - A A','A-(A-A)','A A A - -']);
check(['- - A A A','A-A-A','A A - A -']);
check(['/ 12 * 003 5','12/(003*5)','12 003 5 * /']);
check(['* + A B - C D','(A+B)*(C-D)','AB+CD-*']);
check(['123456789','123456789','123456789']);
check(['- A '.repeat(31)+'A','A-('.repeat(30)+'A-A'+')'.repeat(30),'A '.repeat(32)+'-'.repeat(31)]);
assert.equal(expressionLesson('(((A)))',3).forms[1],'A');
for(const [raw,mode] of [['',3],['A+',3],['-A',3],['()A',3],['(A',3],['A)',3],['A(B)',3],
 ['+1',1],['+12',1],['A B',1],['AB',7],['A+',7],['A B + +',7],['(A)',7],['A^B',3],
 ['1'.repeat(10),3],['A+'.repeat(32)+'A',3]])assert.throws(()=>expressionLesson(raw,mode),raw);
console.log('OK:',cases,'expression conversions,',frames,'Wasm frames and invalid inputs');
