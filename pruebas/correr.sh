#!/usr/bin/env bash
# Compiles every program in this folder and checks it against its own header:
#   # espera: <stdout line>   # entrada: <stdin line>
#   # falla: <runtime error>  # error: <compile error>
#   bash correr.sh [part of]     e.g. 1 2 and 2 2, at the same time
cd "$(dirname "$0")" || exit 2
export ADN_SIN_VENTANA=1          # no window opens while the battery runs
adn=../compilador/adn.exe
sal=$(mktemp -d); trap 'rm -rf "$sal"' EXIT
bien=0; mal=0; n_de=0; parte=${1:-1}; de=${2:-1}
campo(){ sed -n "s/^# $1:\( \|\$\)//p" "$2"; }
for f in *.adn; do
  n_de=$((n_de+1)); [ $((n_de % de)) -eq $((parte % de)) ] || continue
  n=${f%.adn}; motivo=
  error=$(campo error "$f"); falla=$(campo falla "$f")
  dicho=$("$adn" "$f" "$(cygpath -w "$sal/$n.exe")" 2>&1); cod=$?
  if [ -n "$error" ]; then
    { [ $cod -eq 1 ] && [[ $dicho == *"$error"* ]] && [ ! -e "$sal/$n.exe" ]; } || motivo="compile: cod $cod, $dicho"
  elif [ $cod -ne 0 ]; then motivo="compile: cod $cod, $dicho"
  else
    campo entrada "$f" > "$sal/in"; campo espera "$f" > "$sal/quiero"
    timeout 20 "$sal/$n.exe" < "$sal/in" > "$sal/out" 2> "$sal/err"; cod=$?
    cmp -s "$sal/out" "$sal/quiero" || motivo="stdout: $(cat "$sal/out")"
    if [ -n "$falla" ]; then { [ $cod -eq 1 ] && grep -qF "$falla" "$sal/err"; } || motivo+=" stderr: cod $cod $(cat "$sal/err")"
    else [ $cod -eq 0 ] || motivo+=" cod $cod $(cat "$sal/err")"; fi
  fi
  if [ -z "$motivo" ]; then bien=$((bien+1)); else mal=$((mal+1)); echo "MAL $n -> $motivo"; fi
done
echo "bien: $bien  mal: $mal"
[ $mal -eq 0 ]
