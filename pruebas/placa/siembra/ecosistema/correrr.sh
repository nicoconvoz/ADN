# bash correrm.sh folder seed base camada
cd "$(dirname "$0")"; node mesasr.js $1 $2 $3 $4 >/dev/null; cd $1; "/e/IDEAS/Romper Limites/ADN/compilador/adn.exe" entero.adn </dev/null >/dev/null; cp ../siembra8/entero.exe.placa .
./entero.exe </dev/null > v.txt 2>&1 & P=$!; for i in $(seq 1 27); do grep -aq "fin del parte" v.txt && break; kill -0 $P 2>/dev/null || break; sleep 2; done; kill $P 2>/dev/null; echo "$1 vuelta $i filas $(grep -ac '| ronda' v.txt)"
