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
const {buildConversion,lessonTreeShape,lessonTreePanel,singleTreeExample,forestExample}=runInNewContext([
 part('const entities=', 'const theme='),
 part('const practiceCodes=', '// 每个模式独立保存'),
 part('function parseTree(', 'function generationLimit('),
 part('function readForest(', 'function buildIterative('),
 part('function structureNode(', 'function threadDiagram('),
 part('function siblingTreeLayout(', 'function renderTreeLesson('),
 part('const singleTreeExample=', 'function ftRandom('),
 '({buildConversion,lessonTreeShape,lessonTreePanel,singleTreeExample,forestExample})'
].join('\n'),{atob});

// The horizontal unit equals the level height. A unit offset gives a 45° edge.
function check(g,uniform=false){
 const shape=lessonTreeShape(g,true);
 const {ids,up,x,depth,units}=shape,rows=new Map();
 for(const i of ids){
  assert(x[i]>=.5&&x[i]<=units-.5);
  const row=rows.get(depth[i])||[];
  for(const other of row)assert(Math.abs(x[i]-other)>=1);
  row.push(x[i]);rows.set(depth[i],row);
  const l=g.left[i],r=g.right[i];
  if(l&&r)assert.equal(x[i]-x[l],x[r]-x[i]);
  if(!up[i])continue;
  const p=up[i],offset=(g.left[p]===i?1:-1)*(x[p]-x[i]);
  assert.equal(depth[i],depth[p]+1);
  assert(offset>=1);
  if(uniform)assert.equal(offset,1);
 }
 return shape;
}
const labels=Array.from('ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789');
for(const [raw,uniform] of [[singleTreeExample,true],[forestExample,false],['A',true],
 [labels.join(', '),true],[labels.map((c,i)=>i?c+'('+labels[i-1]+')':c).join(', '),true]]){
 const forward=buildConversion(raw,0),shape=check(forward,uniform);
 assert.deepEqual(check(buildConversion(forward.forms[1],1),uniform),shape);
 assert.deepEqual(check({...forward,convert:false,forest:true},uniform),shape);
}
// Check the displayed edge slopes after the view applies its horizontal and vertical scales.
const demo=buildConversion(singleTreeExample,0);
demo.binShape=check(demo,true);
const svg=lessonTreePanel(demo,demo.steps.at(-1),true,true,'转换后的二叉树');
const edges=Array.from(svg.matchAll(/d="M([0-9.]+) ([0-9.]+)L([0-9.]+) ([0-9.]+)"/g));
assert.equal(edges.length,6);
for(const [,x,y,u,v] of edges)assert.equal(Math.abs(u-x),v-y);

// Include dense trees with inward-facing branches and a right child entered first.
check(buildConversion('A, C(A右), B(A左), E(B右), F(C左)',1));
check(buildConversion(labels.map((c,i)=>i?c+'('+labels[(i-1)>>1]+(i%2?'左':'右')+')':c).join(', '),1));
console.log('OK: sibling-tree geometry, forward/reverse conversion, traversal, 62-node chains and dense trees');
