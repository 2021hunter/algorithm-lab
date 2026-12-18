// Exercise the embedded C/C++ modules without a browser or third-party packages.
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import {runInNewContext} from 'node:vm';

const page=readFileSync(new URL('../index.html',import.meta.url),'utf8');
function section(begin,end){
  const from=page.indexOf(begin),to=page.indexOf(end,from);
  assert(from>=0 && to>from,begin);
  return page.slice(from,to);
}
const {algorithms,taggedTrace,trace,sortPresets,sequenceText}=runInNewContext([
  section('const algorithms={','const $ = id =>'),
  section('function taggedTrace(','function buildComparison('),
  '({algorithms,taggedTrace,trace,sortPresets,sequenceText})'
].join('\n'),{atob});

// Use the same preset objects as the selector. Ordinary arrays keep halving dk.
const {insertionSort:insert,binaryInsertionSort:binary,shellSort:shell}=sortPresets;
assert.equal(insert,binary);
assert.equal(insert.length,5);
assert.equal(shell.length,4);
assert.equal(sequenceText(insert[0]),'49, 38, 65, 97, 76, 13, 27, 49');
assert.equal(sequenceText(shell[0]),sequenceText(insert[0])+', 55, 04');
for(const [id,presets] of Object.entries(sortPresets)){
  for(const items of presets){
    const run=taggedTrace(id,items);
    const expected=[...items].sort((a,b)=>a-b);
    assert.deepEqual([...run.steps.at(-1).values],expected);
    assert.equal(run.steps.at(-1).round,id==='shellSort'?3:7);
    if(id!=='shellSort'){
      assert.equal(run.changed.size,0);
      continue;
    }
    for(const lang of ['c','cpp']){
      const {steps,rounds,code}=trace(id,items,lang);
      assert.deepEqual(Array.from(rounds,r=>steps[r.start].vars.dk),[5,3,1]);
      assert(code.includes('ShellSort(A, n, 1);'));
      if(items===shell[0]){
        assert.deepEqual(Array.from(rounds,r=>[...steps[r.stop-1].values]),[
          [13,27,49,55,4,49,38,65,97,76],
          [13,4,49,38,27,49,55,65,97,76],
          expected
        ]);
      }
    }
  }
}
const custom=trace('shellSort',[...shell[0]],'c');
assert.deepEqual(Array.from(custom.rounds,r=>custom.steps[r.start].vars.dk),[5,2,1]);
assert(custom.code.includes('ShellSort(A, n, 0);'));
console.log('OK: insertion and Shell sort presets, gap sequences and round results');

let count=0,frames=0,seed=97;
for(const [id,meta] of Object.entries(algorithms)){
  const cases=[[5,3,5,2,8,3,1,6],[2,2,1],[0,255,0]];
  if(!['radixSort','countingSort'].includes(id))cases.push([0.5,-2,0.5,0,-2]);
  for(const n of [2,3,5,8,12,13,14,31,64]){
    const order=Array.from({length:n},(_,i)=>i);
    cases.push(order,order.slice().reverse(),order.map(()=>7));
    for(let trial=0;trial<4;trial++){
      cases.push(order.map(()=>{
        seed=(1664525*seed+1013904223)>>>0;
        return (seed>>>16)%13-6;
      }));
    }
  }
  for(const items of cases){
    const run=taggedTrace(id,items);
    const c=run.code.split('\n'),cpp=run.cpp.split('\n');
    ++count;
    for(const s of run.steps){
      ++frames;
      const label=id+' '+s.tag;
      assert(c[s.line-1]?.trim() && cpp[s.cppLine-1]?.trim(),label);
      assert(s.order.every((v,i)=>v===null ? i===s.hole : items[v]===s.values[i]),label);
      if(s.saved!==null)assert(!s.order.includes(s.saved),label);
    }
    const order=run.steps.at(-1).order;
    assert.equal(new Set(order).size,items.length,id);
    assert(order.every((x,i)=>x!==null&&(!i||items[order[i-1]]<=items[x])),id);
    if(meta[4])assert.equal(run.changed.size,0,id);
  }
}
assert.deepEqual([...taggedTrace('selectionSort',[2,2,1]).changed],[1,0]);
assert.equal(taggedTrace('selectionSort',[1,2,2]).changed.size,0);
console.log('OK:',count,'sorts,',frames,'frames with original positions and paired source lines');
