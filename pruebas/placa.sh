#!/usr/bin/env bash
# The battery passes with or without a video card, because the rowers give the same answers. This one asks for the card:
# each program has to do works there, and say the same as with ADN_PLACA=0.
#   bash placa.sh
cd "$(dirname "$0")" || exit 2
adn=../compilador/adn.exe
sal=$(mktemp -d); trap 'rm -rf "$sal"' EXIT
mal=0
for f in 14[4-9]_placa*.adn; do
  n=${f%.adn}
  "$adn" "$f" "$(cygpath -w "$sal/$n.exe")" </dev/null >/dev/null || { echo "MAL $n -> compile"; mal=1; continue; }
  ADN_PLACA_DICE=1 timeout 40 "$sal/$n.exe" </dev/null >"$sal/con" 2>"$sal/dice"; a=$?
  ADN_PLACA=0 timeout 40 "$sal/$n.exe" </dev/null >"$sal/sin" 2>/dev/null; b=$?
  hechos=$(sed -n 's/^placa: \([0-9]*\) hechos.*/\1/p' "$sal/dice" | tail -1)
  if [ $a -ne 0 ] || [ $b -ne 0 ] || ! cmp -s "$sal/con" "$sal/sin"; then echo "MAL $n -> cod $a $b, not the same"; mal=1
  elif [ "${hechos:-0}" -eq 0 ]; then echo "MAL $n -> the card did nothing"; mal=1
  else echo "bien $n: $(tail -1 "$sal/dice")"; fi
done
exit $mal
