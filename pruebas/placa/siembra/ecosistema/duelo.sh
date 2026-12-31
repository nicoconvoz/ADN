# bash duelo.sh old.txt new.txt starts base world... : both in the same places, hunters as the old one swims
cd "$(dirname "$0")"; a=$1; b=$2; n=$3; s=$4; shift 4; C="/e/IDEAS/Romper Limites/ADN/compilador/adn.exe"; W=("$@"); h=$(( (${#W[@]}+1)/2 ))
node probar_mundo.js dva $a $n $s "${W[@]:0:$h}"; node probar_mundo.js dvb $a $n $s "${W[@]:$h}"; node probar_mundo.js dna $b $n $s "${W[@]:0:$h}"; node probar_mundo.js dnb $b $n $s "${W[@]:$h}"
run(){ (cd $1; "$C" cola.adn </dev/null | grep -v Listo; timeout 55 ./cola.exe </dev/null > v.txt); }; (run dva; run dvb)& (run dna; run dnb)& wait; node leeduelo.js
