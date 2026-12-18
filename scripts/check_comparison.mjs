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
const {algorithms,taggedTrace,trace,sortPresets,sequenceText,textbookSequence,maxHeapSample,countingSample}=runInNewContext([
  section('const algorithms={','const $ = id =>'),
  section('function taggedTrace(','function buildComparison('),
  '({algorithms,taggedTrace,trace,sortPresets,sequenceText,textbookSequence,maxHeapSample,countingSample})'
].join('\n'),{atob});

// Use the same preset objects as the selector. Ordinary arrays keep halving dk.
const {insertionSort:insert,binaryInsertionSort:binary,shellSort:shell}=sortPresets;
assert.equal(insert,binary);
assert.equal(insert.length,5);
assert.equal(shell.length,4);
assert.equal(sequenceText(insert[0]),'49, 38, 65, 97, 76, 13, 27, 49');
assert.equal(sequenceText(shell[0]),sequenceText(insert[0])+', 55, 04');
for(const [id,presets] of Object.entries({insertionSort:insert,binaryInsertionSort:binary,shellSort:shell})){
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

const {bubbleSort:bubble,quickSort:quick}=sortPresets;
assert.deepEqual(Array.from(bubble,sequenceText),[
  sequenceText(insert[0]),'0, 14, 26, 29, 41, 52','25, 84, 21, 47, 15, 27, 68, 35, 20','8, 9, 10, 4, 5, 6, 20, 1, 2'
]);
assert.deepEqual(Array.from(quick,sequenceText),[
  sequenceText(insert[0]),'46, 79, 56, 38, 40, 84','92, 96, 88, 42, 30, 35, 110, 100'
]);
for(const lang of ['c','cpp']){
  for(const id of ['bubbleSort','bubbleBack']){
    for(const input of bubble){
      const run=trace(id,input,lang),last=run.steps.at(-1);
      assert.deepEqual([...last.values],[...input].sort((a,b)=>a-b));
      if(input===bubble[1])assert.deepEqual([run.rounds.length,last.comparisons,last.writes],[1,5,0]);
    }
  }
  for(const input of [...quick,[2,1],Array(64).fill(7),Array.from({length:64},(_,i)=>i)]){
    const {steps,rounds}=trace('quickSort',input,lang);
    const end=steps.at(-1);
    assert.deepEqual([...end.values],[...input].sort((a,b)=>a-b));
    assert.equal(end.tree.nodes.length,input.length);
    assert.equal(end.tree.nodes.filter(n=>n.at!==undefined).length,rounds.length);
    for(const [i,s] of steps.entries()){
      const {nodes,active,phase}=s.tree;
      if(s.tag==='qp'){
        assert.equal(phase,'partition');
        const {low,high}=s.vars;
        assert.deepEqual(nodes[active].values,s.values.slice(low,high+1));
      }else if(s.tag==='qf'){
        assert.equal(phase,'split');
        assert.equal(nodes[active].index,s.vars.low);
        assert.equal(nodes[active].at,i);
        for(const child of nodes.filter(n=>n.parent===active)){
          assert.equal(child.depth,nodes[active].depth+1);
          assert.deepEqual(child.values,s.values.slice(child.low,child.high+1));
        }
      }else if(s!==end)assert.equal(s.tree,steps[i-1].tree);
    }
    if(input===quick[0]){
      const groups=step=>Array.from(steps[step-1].tree.nodes,n=>n.values.join(','));
      assert.deepEqual(groups(18),['49,38,65,97,76,13,27,49']);
      assert.deepEqual(groups(19),['49','27,38,13','76,97,65,49']);
      assert.deepEqual(groups(41),['49','27','76','13','38','49,65','97']);
      assert.deepEqual(groups(46),['49','27','76','13','38','49','97','65']);
      assert.deepEqual(Array.from(end.tree.nodes,n=>n.parent),[-1,0,0,1,1,2,2,5]);
      assert.equal(end.tree.depth,4);
    }
  }
}
console.log('OK: both bubble directions and QuickSort recursion snapshots in C and C++');

assert.equal(sequenceText(maxHeapSample),'53, 17, 78, 09, 45, 65, 87, 32');
assert.equal(sequenceText([...maxHeapSample]),'53, 17, 78, 9, 45, 65, 87, 32');
for(const lang of ['c','cpp']){
  for(const id of ['selectionSort','selectionMax']){
    const run=trace(id,textbookSequence,lang);
    assert.equal(run.rounds.length,7);
    assert.deepEqual([...run.steps.at(-1).values],[13,27,38,49,49,65,76,97]);
  }
  const heap=trace('heapSort',maxHeapSample,lang);
  assert.deepEqual(Array.from(heap.rounds,r=>r.heapComparisons),[9,4,3,2,3,2,1,0]);
  assert.deepEqual(Array.from(heap.steps.filter(s=>s.round===1&&s.tag==='ht'),s=>s.buildRoot),[4,3,2,1]);
  for(const id of ['heapSort','minHeapSort']){
    for(const items of [[2,1],[1,4,3,2],maxHeapSample,[0,-1,0,-1],Array(64).fill(7)]){
      const {steps,rounds}=trace(id,items,lang);
      let total=0;
      for(const r of rounds){
        let count=0;
        for(const s of steps.slice(r.start,r.stop)){
          if(s.tag==='hc'||s.tag==='hk')++count;
          assert.equal(s.roundComparisons,count);
          assert.equal(s.comparisons,total+count);
        }
        assert.equal(r.heapComparisons,count);
        total+=count;
      }
      assert.equal(rounds.at(-1).heapComparisons,0);
      assert.equal(total,steps.at(-1).comparisons);
    }
  }
  assert.equal(heap.steps[1].label,'A[0] ← 09');
  assert.equal(heap.steps[2].label,'09 < 32');
  assert.deepEqual([...heap.steps.find(s=>s.tag==='heapBuilt').values],[87,45,78,32,17,65,53,9]);
  assert.deepEqual([...heap.steps.at(-1).values],[9,17,32,45,53,65,78,87]);
  assert(heap.code.includes('53, 17, 78, 9, 45, 65, 87, 32'));
}
console.log('OK: selection and heap defaults, per-round comparisons, padded labels and numeric exports');

const {mergeSort:merge,radixSort:radix}=sortPresets;
assert.deepEqual(Array.from(merge,sequenceText),[
  '49, 38, 65, 97, 76, 13, 27','1, 2, 6, 4, 5, 3, 8, 7',
  '25, 50, 15, 35, 80, 85, 20, 40, 36, 70','03, 87, 512, 61, 908, 170, 897, 275, 653, 462'
]);
assert.deepEqual(Array.from(radix,sequenceText),[
  '278, 109, 063, 930, 589, 184, 505, 269, 008, 083',
  '05, 46, 13, 55, 94, 17, 42','110, 119, 007, 911, 114, 120, 122',
  '93, 946, 372, 9, 146, 151, 301, 485, 236, 327, 43, 892','12, 2, 16, 30, 28, 10, 16, 20, 6, 18'
]);
assert.equal(sequenceText(countingSample),'2, 4, 3, 0, 2, 3');
for(const lang of ['c','cpp']){
  for(const [id,sets] of Object.entries({mergeSort:merge,radixSort:radix,radixMSD:radix,countingSort:[countingSample]})){
    for(const xs of sets){
      const {steps,code}=trace(id,xs,lang);
      assert.deepEqual([...steps.at(-1).values],[...xs].sort((a,b)=>a-b));
      assert(code.replace(/\s+/g,' ').includes(xs.join(', ')));
      if(xs===radix[0]){
        assert(steps[9].label.startsWith('008 →'));
        assert.deepEqual([...steps.at(-1).dist.out],[8,2,9,1,5,7,0,6,4,3]);
      }
      if(xs===merge[3])assert(steps.some(s=>s.label==='A[0] ← 03'));
      if(id==='countingSort'){
        assert.deepEqual([...steps[6].dist.counts],[1,0,2,2,1]);
        assert.deepEqual([...steps.at(-1).dist.out],[3,0,4,2,5,1]);
      }
    }
  }
}
console.log('OK: merge, radix and counting examples, leading zeros and decimal exports');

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
