// every list of a function lives in one strip, each one in its own place
const fs=require('fs');const D=__dirname+'/';let s=fs.readFileSync(D+'nado_limpio.cl','utf8');const i=s.indexOf('f_nado(');let a=s.slice(0,i),b=s.slice(i);let o=0;const at={};
b=b.replace(/ int v_(\w+)\[(\d+)\];/g,(m,n,c)=>{at[n]=o;o+=+c;return''});if(/ long v_\w+\[/.test(b))throw Error('lista larga');
b=b.replace(/v_(\w+)\[/g,(m,n)=>n in at?`${process.argv[2]==='g'?'MM(':'m['}${at[n]}+`:m);
b=b.replace(/int\*F\)\{/,`int*F){int m[${o}];`);fs.writeFileSync(D+'nado.cl',a+b);console.log('tira de',o,'casillas');
