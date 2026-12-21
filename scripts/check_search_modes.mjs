// Execute the same offline Wasm lessons and step adapters as the browser.
import {readFileSync} from 'node:fs';
import {runInNewContext} from 'node:vm';
import assert from 'node:assert/strict';

const page=readFileSync(new URL('../index.html',import.meta.url),'utf8');
function section(begin,end){
  const i=page.indexOf(begin),j=page.indexOf(end,i);
  assert(i>=0&&j>i,begin);
  return page.slice(i,j);
}
const definitions=['rbBinary','rbSource','treeCpp','multiCodes','multiBinary','hashCodes','hashBinary','searchCodes','searchBinary'];
const lines=page.split('\n');
const {buildHash,buildMulti,buildRB,buildSearch,multiCodes,rotations,rbCases}=runInNewContext([
  ...definitions.map(name=>lines.find(line=>line.startsWith('const '+name+'='))),
  section('const rbNames=', 'function layoutRB('),
  section('let multiModule','function explainMulti('),
  section('const searchKinds=', 'const hashMean='),
  section('function buildSearch(', 'function searchGap('),
  section('const rotations=', 'function drawRotationGuide('),
  section('const rbCases=', 'function renderChallenge('),
  '({buildHash,buildMulti,buildRB,buildSearch,multiCodes,rotations,rbCases})'
].join('\n'),{atob});

function validate(lesson,view){
  assert.equal(lesson.rounds[0].start,0);
  assert.equal(lesson.rounds.at(-1).stop,lesson.steps.length);
  for(const step of lesson.steps){
    assert(step.label&&step.why,step.tag);
    for(const lang of ['code','cpp'])assert(view(step)[lang].split('\n')[step.line-1]?.trim(),step.tag);
  }
}
const actions=[{kind:'remove',key:6},{kind:'add',key:11},{kind:'add',key:16},{kind:'rehash',key:13}];
for(let policy=0;policy<5;policy++){
  const config={m:7,p:5,fn:1,policy,places:0,seed:31};
  const lesson=buildHash([1,6,11],11,config,actions);
  validate(lesson,()=>lesson.view);
  const {steps,starts}=lesson;
  assert.equal(steps[starts[1]-1].snapshot.n,2);
  assert.equal(steps[starts[2]-1].snapshot.n,2);
  assert.equal(steps[starts[3]-1].snapshot.n,3);
  assert.equal(steps[starts[3]].snapshot.m,7);
  assert.equal(steps[starts[3]+1].snapshot.n,0);
  assert.equal(steps.at(-1).snapshot.m,13);
  assert.equal(steps.at(-1).snapshot.n,3);
  assert.equal(steps.at(-1).tag,'HIT');
  assert.equal(steps.filter(s=>s.type==='迁移').length,3);
  assert(!steps.at(-1).snapshot.head.includes(-2));
  if(policy===0){
    assert(steps.some(s=>s.tag==='TOMB'));
    assert.equal(steps[starts[2]-1].snapshot.head[2],-2);
    assert.equal(steps[starts[3]-1].snapshot.head[2],4);
  }
}
const ops=[45,24,53,12,37,50,61,90,30,26,85,3,20,33].map(key=>({key,op:0}));
for(let m=3;m<=8;m++){
  for(const [low,high] of [[24,53],[24,24],[31,32],[-99,-1],[91,102],[-9999,9999]]){
    const lesson=buildMulti(ops,30,true,m,true,{low,high});
    const result=lesson.steps.at(-1).matches;
    validate(lesson,s=>multiCodes[s.fn]);
    const data=[3,12,20,24,26,30,33,37,45,50,53,61,85,90];
    assert.deepEqual([...result],data.filter(v=>low<=v&&v<=high));
    assert.equal(lesson.steps[lesson.lookup].matches.length,0);
    if(low===24&&high===53&&m===4)assert(lesson.steps.some(s=>s.tag==='FOLLOW'));
  }
  const empty=buildMulti([...ops,...ops.map(({key})=>({key,op:1}))],30,true,m,true,{low:0,high:90});
  assert.equal(empty.steps.at(-1).matches.length,0);
}
for(const [kind,{values}] of Object.entries(rotations)){
  const g=buildSearch('avl',values,20,4,false);
  assert(g.steps.find(s=>s.type==='失衡').why.includes(kind));
  const turns=g.steps.filter(s=>['LEFT','RIGHT'].includes(s.tag)).map(s=>s.tag).join(',');
  assert.equal(turns,({LL:'RIGHT',RR:'LEFT',LR:'LEFT,RIGHT',RL:'RIGHT,LEFT'})[kind]);
}
for(const [mode,hit,miss] of [['bst',28,35],['avl',17,24]]){
  const values=[1,2,3,4,5,6,7];
  const stats=buildSearch(mode,values,7,4,false).steps.at(-1).asl;
  assert.equal(stats.success,hit);
  assert.equal(stats.failure,miss);
  const empty=buildSearch(mode,values,7,4,false,values).steps.at(-1).asl;
  assert.equal(empty.hit.length,0);
  assert.equal(empty.failure,0);
}
for(const [tag,,example] of rbCases){
  for(const offset of [0,24]){
    const ops=example.map(v=>({op:v<0?1:0,key:Math.abs(v)+offset}));
    const lesson=buildRB(ops,ops.at(-1).key);
    assert(lesson.steps.some(s=>s.round===ops.length-1&&s.tag===tag),tag);
    validate(lesson,s=>lesson.sources[s.op]);
  }
}
console.log('OK: hash actions, B+ ranges, BST/AVL ASL, four rotations and eight red-black drills');
