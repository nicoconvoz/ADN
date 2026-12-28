// the tree as rules: what each division leaves, once
const log=console.log;const {root,nodes,leaves}=require('./zigoto.js');const FAM={P0:1,AB:2,MS:3,E:4,C:5,D:6};
const KINDS=['muere','piel','neurona','sosten','faringe','musculo','intestino','germinal','otra'];// -1..-9
const first={a:1,l:1,d:1,p:0,r:0,v:0},axis={a:1,p:1,l:2,r:2,d:3,v:3};
const rules=[],idx=new Map();
const put=n=>{if(n.leaf)return -1-KINDS.indexOf(n.kind);let [u,o]=n.kids;if(!first[u.letter])[u,o]=[o,u];n.kids=[u,o];const a=put(u),b=put(o);const ax=axis[u.letter]||1;const k=[FAM[n.id]||0,ax,a,b].join();if(!idx.has(k)){rules.push([FAM[n.id]||0,ax,a,b]);idx.set(k,rules.length)}n.rule=idx.get(k);return n.rule};put(root);
// the hours: a family and a generation
nodes.forEach(n=>{if(FAM[n.id]){n.fam=FAM[n.id];n.gen=0}else{n.fam=n.from.fam;n.gen=n.from.gen+1}});
const H=[];nodes.filter(n=>!n.leaf&&n.t!==undefined&&n.t<600).forEach(n=>{((H[n.fam]=H[n.fam]||[])[n.gen]=H[n.fam][n.gen]||[]).push(n.t)});
const hours=[];for(let f=1;f<=6;f++){let last=0;hours[f]=[];const top=Math.max(...nodes.filter(n=>n.fam===f&&!n.leaf).map(n=>n.gen));for(let g=0;g<=top;g++){const v=H[f][g];let t=v&&v.filter(x=>x!==undefined).length?Math.round(v.reduce((a,b)=>a+b)/v.length):last+45;if(t<=last&&(f>1||g>0))t=last+10;hours[f][g]=t;last=t}}
module.exports={rules,hours,root,nodes,leaves,KINDS};
if(require.main===module){log('reglas',rules.length,'de 670 divisiones; ejes',[1,2,3].map(a=>rules.filter(r=>r[1]===a).length));log(hours.slice(1).map(h=>h.join(' ')).join('\n'))}
