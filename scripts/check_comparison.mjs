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
const {algorithms,taggedTrace}=runInNewContext([
  section('const algorithms={','const $ = id =>'),
  section('function taggedTrace(','function buildComparison('),
  '({algorithms,taggedTrace})'
].join('\n'),{atob});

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
