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
const specs=runInNewContext([
 part('const entities=', 'const theme='),
 part('const practiceCodes=', '// 每个模式独立保存'),
 part('function linearCommands(', "$('linearTools').onsubmit"),
 part('const labCell=', 'practiceSpecs.sharedStack='),
 'practiceSpecs'
].join('\n'),{atob});
let frames=0;
function lesson(key,raw,extra='',mode=0){
 const g=specs[key].build(raw,extra,mode);
 let offset=0;
 for(const round of g.rounds){
  assert.equal(round.start,offset);
  assert(round.stop>round.start);
  offset=round.stop;
 }
 assert.equal(offset,g.steps.length);
 const sources=[g.code,g.cpp].map(text=>text.split('\n'));
 for(const s of g.steps){
  frames++;
  assert(s.label&&s.type&&s.why,key);
  for(const code of sources){
   for(const event of s.left?[s.left,s.right]:[s])assert(code[event.line-1]?.trim(),key);
  }
 }
 return g;
}
for(const [key,spec] of Object.entries(specs))lesson(key,...spec.sample);
for(const key of ['seqStack','stackQueue','queueStack']){
 const g=lesson(key,'出, 入-1, 入0, 入2, 读, 出, 读, 出, 读','2');
 assert.equal(g.steps.filter(s=>s.type==='拒绝').length,3);
 assert.equal(g.steps.at(-1).count,0);
 assert.equal(g.steps.at(-1).history.join(','),key==='stackQueue'?'读 -1,出 -1,读 0,出 0':'读 0,出 0,读 -1,出 -1');
 assert.equal(g.steps[g.rounds[4].stop-1].count,2);
 assert.throws(()=>lesson(key,'入','5'));
}
const fifo=lesson('stackQueue','入5,入9,读,入7,出,出,出','3');
assert.equal(fifo.steps.at(-1).transfers,3);
assert.equal(fifo.steps.at(-1).history.join(','),'读 5,出 5,出 9,出 7');
for(const [key,raw,want] of [
 ['prefixEval','- / -17 4 -3',-1],['prefixEval','/ 5 - 4 4','除数为零'],
 ['prefixEval','+ 7','操作数不足'],['prefixEval','1 2','操作数多余'],
 ['infixEval','2*(-3+9) / 5',2],['infixEval','20/5/2',2],['infixEval','8-3-2',3],
 ['infixEval','-(2+1)','缺少操作数'],['infixEval','12/(3-3)','除数为零'],
 ['infixEval','-2147483648 / -1','整数溢出'],['infixEval','(1+2','缺少右括号'],
 ['infixEval','2+1)','缺少左括号'],['infixEval','1 2','缺少运算符']
]){
 const end=lesson(key,raw).steps.at(-1);
 assert.equal(typeof want==='number'?end.nums[0]:end.label,want,raw);
}
for(let n=1;n<=8;n++){
 const g=lesson('hanoi',String(n)),pos=Array(n).fill(0);
 let moves=0;
 for(const s of g.steps){
  if(s.tag==='hnMove'){
   const {disk,from,to}=s;
   assert.equal(pos[disk-1],from);
   assert(pos.slice(0,disk-1).every(p=>p!==from&&p!==to));
   pos[disk-1]=to;
   moves++;
  }
  assert.equal(s.count,moves);
  assert.deepEqual([...s.pos],pos);
 }
 assert.equal(moves,2**n-1);
 assert.equal(g.steps.at(-1).stack.length,0);
 assert(pos.every(p=>p===2));
}
for(const mode of [0,1])for(let n=0;n<=(mode?10:12);n++){
 const g=lesson('recursion',String(n),'',mode),s=g.steps.at(-1);
 assert.equal(s.left.frames.length,0);
 assert.equal(s.right.value,g.result);
 assert.equal(s.right.x,n);
 if(mode&&n===5)assert.equal(s.left.calls,15);
}
console.log('OK: linear simulations, expressions, Hanoi moves and recursion, '+frames+' Wasm frames');
