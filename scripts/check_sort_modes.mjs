// Validate both embedded engines, event boundaries and standalone downloads.
import assert from 'node:assert/strict';
import {readFileSync, writeFileSync, mkdtempSync, rmSync} from 'node:fs';
import {tmpdir} from 'node:os';
import {join} from 'node:path';
import {execFileSync} from 'node:child_process';
import {runInNewContext} from 'node:vm';

const page=readFileSync(new URL('../index.html',import.meta.url),'utf8');
const trace=runInNewContext(page.slice(page.indexOf('const algorithms={'),page.indexOf('const $ = id =>'))+'\ntrace',{atob});
let count=0;
const dir=mkdtempSync(join(tmpdir(),'sort-modes-'));
function verify(id,input,options,native=false){
  const {mode,param,value}=options;
  const expected=input.slice().sort((a,b)=>a-b);
  const heap=mode==='insert'||mode==='delete';
  if(mode==='insert')expected.push(value),expected.sort((a,b)=>a-b);
  if(mode==='delete')param?expected.shift():expected.pop();
  let previous;
  for(const lang of ['c','cpp']){
    const {steps,rounds,coreLines,code}=trace(id,input,lang,options);
    const output=[...steps.at(-1).values];
    assert.deepEqual(heap?output.slice().sort((a,b)=>a-b):output,expected);
    if(heap)for(let i=1;i<output.length;i++){
      const parent=output[(i-1)>>1];
      assert(param?parent<=output[i]:parent>=output[i]);
    }
    assert(steps.every(s=>s.line>=1&&s.line<=coreLines.length&&s.round>=1));
    assert.equal(rounds[0].start,0);
    for(const key of ['comparisons','moves','writes']){
      assert.equal(rounds.reduce((v,r)=>v+r[key],0),steps.at(-1)[key]);
    }
    if(mode==='merge'){
      assert.equal(rounds.length,Math.ceil(Math.log2(input.length)));
      for(const r of rounds){
        const row=steps[r.stop-1].values;
        for(let i=0;i<input.length;i+=2*r.width){
          assert.deepEqual([...row.slice(i,i+2*r.width)],input.slice(i,i+2*r.width).sort((a,b)=>a-b));
        }
      }
    }
    if(mode==='shell')assert.deepEqual(Array.from(rounds,r=>steps[r.start].vars.dk),options.gaps);
    if(id==='quickSort')assert(steps.every(s=>s.tree)&&steps.at(-1).tree.nodes.length===input.length);
    const frames=steps.map(s=>[s.tag,s.line,s.comparisons,s.moves,s.values]);
    if(previous)assert.deepEqual(previous,frames);
    previous=frames;
    if(native){
      const src=join(dir,'lesson.'+lang), exe=join(dir,'lesson');
      writeFileSync(src,code);
      execFileSync(lang==='c'?'clang':'clang++',[lang==='c'?'-std=c11':'-std=c++17','-Wall','-Wextra','-Werror','-pedantic',src,'-o',exe]);
      assert.deepEqual(execFileSync(exe,{encoding:'utf8'}).trim().split(/\s+/).map(Number),output);
    }
    count++;
  }
}
try{
  const samples=[[49,38,65,97,76,13,27,49],[0,0],[-1.5,9], [3,2,1],Array(21).fill(7),
    ...Array.from({length:63},(_,k)=>Array.from({length:k+2},(_,i)=>(i*i+17*k)%23-9))];
  for(const [i,a] of samples.entries()){
    verify('mergeSort',a,{mode:'merge'},i===0);
    for(const mode of ['hole','exchange'])for(let param=0;param<=3;param++)
      verify('quickSort',a,{mode,param},i===0);
    verify('shellSort',a,{mode:'shell',gaps:[7,4,2,1].filter(d=>d<a.length)},i===0);
    for(const param of [0,1])for(const mode of ['insert','delete']){
      if(mode==='insert'&&a.length===64)continue;
      verify(param?'minHeapSort':'heapSort',a,{mode,param,value:param?-42:110},i===0);
    }
  }
  console.log('OK:',count,'C/C++ mode traces, 28 native programs');
}finally{rmSync(dir,{recursive:true,force:true})}
