// the program without its window: the same steps, and what the test looks at
const fs=require('fs');let s=fs.readFileSync(process.argv[2],'utf8');const r=(a,b)=>{const n=s.split(a).length-1;if(n!==1)throw Error(n+': '+a);s=s.replace(a,()=>b)};
s=s.replace(/^    #DIBUJO\n[\s\S]*?^    #FIN DEL DIBUJO\n/m,'');r('\n        FL s 33 A\n','\n');r('FI s INT A\n','FI s 0 0 0 0 A\n');r('Z sigue si A\n','Z sigue si A\nZ suma 0 A\nZ nudo 0 A\n');
r('            #MIRAR\n',`            Z i 1 A
            G i H<= n
                Z suma suma BJ i BO (LF x i BJ 3 BO LF y i BJ 7 BO LF z i) A
                Z i i BJ 1 A
            TAA
            Z i 1 A
            G i H<= FH hilo
                Z nudo nudo BJ i BO (LF hilo i BO 1000 BJ LF cuerda i) A
                Z i i BJ 1 A
            TAA
            V suma, nudo A
`);
r('        #PASO\n',process.argv[4]||`        S pasos H== 1 NQ pasos OJ 100 H== 0 T V pasos, lejosx, lejosy, rumbo A TAA
        # el toque en la nariz
        S pasos H== 300 T Z toque 300 A TAA
        S pasos H== 500 T Z sigue no A TAA
        S pasos H== 500 T Z vez 6 A TAA
`);fs.writeFileSync(process.argv[3],s.split('\n').filter(l=>!/^\s*#/.test(l)).join('\n'));
