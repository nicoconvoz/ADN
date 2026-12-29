#!/usr/bin/env bash
# The battery passes with or without a video card, because the rowers give the same answers. This one asks for the card:
# each program has to do works there, and say the same as with ADN_PLACA=0. The second time, what was built has to come from the
# file next to the program, and a file that is broken, cut or empty can only cost time.
#   bash placa.sh
cd "$(dirname "$0")" || exit 2
adn=../compilador/adn.exe
sal=$(mktemp -d); trap 'rm -rf "$sal"' EXIT
mal=0
dice(){ sed -n "s/^placa:.* \([0-9]*\) $1.*/\1/p" "$sal/dice" | tail -1; }
vez(){                                  # how it is called, and whether something has to come from the file: 1, 0
  ADN_PLACA_DICE=1 timeout 60 "$sal/$n.exe" </dev/null >"$sal/con" 2>"$sal/dice"; a=$?
  if [ $a -ne 0 ] || ! cmp -s "$sal/con" "$sal/sin"; then echo "MAL $n, $1 -> cod $a, not the same"; mal=1
  elif [ "$(dice hechos)" = 0 ] || [ -z "$(dice hechos)" ]; then echo "MAL $n, $1 -> the card did nothing"; mal=1
  elif [ "$2" = 1 ] && { [ "$(dice traídos)" = 0 ] || [ -z "$(dice traídos)" ]; }; then echo "MAL $n, $1 -> built again"; mal=1
  elif [ "$2" = 0 ] && [ "$(dice traídos)" != 0 ]; then echo "MAL $n, $1 -> nothing should come from there"; mal=1
  else echo "bien $n, $1: $(tail -1 "$sal/dice")"; fi
}
for f in 15[0-9]_placa*.adn 14[4-9]_placa*.adn; do
  n=${f%.adn}; hecho="$sal/$n.exe.placa"
  "$adn" "$f" "$(cygpath -w "$sal/$n.exe")" </dev/null >/dev/null || { echo "MAL $n -> compile"; mal=1; continue; }
  ADN_PLACA=0 timeout 40 "$sal/$n.exe" </dev/null >"$sal/sin" 2>/dev/null || { echo "MAL $n -> without the card"; mal=1; }
  [ -e "$hecho" ] && { echo "MAL $n -> a file without a card"; mal=1; }
  vez "la primera" 0
  vez "la segunda" 1
done
# with the last one: what a file may suffer
bueno="$sal/bueno"; cp "$hecho" "$bueno" || exit 1
largo=$(stat -c %s "$bueno")
for donde in 0 9 17 30 800 $((largo/2)) $((largo-1)); do
  cp "$bueno" "$hecho"
  byte=$(od -An -tu1 -j "$donde" -N 1 "$bueno")
  printf "\\x$(printf %02x $((byte ^ 1)))" | dd of="$hecho" bs=1 seek="$donde" conv=notrunc 2>/dev/null
  vez "roto en $donde" 0
done
head -c $((largo/2)) "$bueno" >"$hecho"; vez "cortado" 0
head -c 10 "$bueno" >"$hecho"; vez "casi vacío" 0
: >"$hecho"; vez "vacío" 0
vez "después" 1
# recompiled: what did not change comes from there, and what is gone leaves the file
escribe(){ for x in "$@"; do printf 'M %s\nL n INT A\nTAG n BO %s A\n\n' "${x%=*}" "${x#*=}"; done; printf 'M principal\n'
  for x in "$@"; do printf 'FP p%s INT A\nFB p%s MI %s (3) A\nV LF p%s 1 A\n' "${x%=*}" "${x%=*}" "${x%=*}" "${x%=*}"; done; echo TGA; }
n=cambia; hecho="$sal/$n.exe.placa"
cambia(){                               # how many come from there, and the functions
  local quiero=$1; shift; escribe "$@" >"$sal/$n.adn"
  "$adn" "$(cygpath -w "$sal/$n.adn")" </dev/null >/dev/null || { echo "MAL $n -> compile"; mal=1; return; }
  ADN_PLACA=0 "$sal/$n.exe" </dev/null >"$sal/sin"
  vez "$*" $((quiero>0))
  [ "$(dice traídos)" = "$quiero" ] || { echo "MAL $n, $* -> not $quiero"; mal=1; }
}
cambia 0 uno=5 dos=6 tres=7; grande=$(stat -c %s "$hecho")
cambia 2 uno=5 dos=8 tres=7
cambia 3 uno=5 dos=8 tres=7
cambia 1 tres=7 cuatro=9
[ "$(stat -c %s "$hecho")" -lt "$grande" ] || { echo "MAL $n -> the file keeps what nobody uses"; mal=1; }
# where it cannot be written
rm "$hecho"; mkdir "$hecho"; vez "sin lugar" 0
ls "$sal" | grep -q '~$' && { echo "MAL -> a file was left halfway"; mal=1; }
exit $mal
