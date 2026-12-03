#!/bin/bash
# usage: bash bonus_test.sh

fail=0
cmp_case() {   # $1 = stdin text, rest = args
    local input="$1"; shift
    exp=$(printf "$input" | ./checker_linux "$@" 2>&1)
    got=$(printf "$input" | ./checker "$@" 2>&1)
    if [ "$exp" != "$got" ]; then
        echo "DIFF  args=[$*] stdin=[$input]"
        echo "      expected: $(echo "$exp" | head -3 | tr '\n' '|')"
        echo "      got:      $(echo "$got" | head -3 | tr '\n' '|')"
        fail=1
    fi
}

echo "== bad arguments =="
cmp_case "" 1 abc
cmp_case "" 1 -/
cmp_case "" 1 1
cmp_case "" 1 2 3 2
cmp_case "" 2147483648
cmp_case "" -2147483649
cmp_case "" 99999999999999999999999
cmp_case "" -
cmp_case "" +
cmp_case "" --
cmp_case "" "1 -"
cmp_case "" "1 +"
cmp_case "" "1 2 3x"
cmp_case "" "1-2"
cmp_case "" "1+2"
cmp_case "" "--5"
cmp_case "" "+-5"
cmp_case "" 0 -0
cmp_case "" 0 +0
cmp_case "" 007 7
cmp_case "" ""
cmp_case "" "" 1
cmp_case "" 1 ""
cmp_case "" "   "
cmp_case "" --simple 1 2
cmp_case "" 1 2 --bench

echo "== valid arguments =="
cmp_case "" -2147483648 2147483647
cmp_case "" +5 3
cmp_case "" "3 2 1"
cmp_case "" "  3   2  1  "
cmp_case "" "3" "2 1"
cmp_case "" 5
cmp_case "" 0

echo "== no args =="
cmp_case ""

echo "== instructions =="
cmp_case "sa\n" 2 1
cmp_case "sa\n" 1 2
cmp_case "" 2 1
cmp_case "" 1 2 3
cmp_case "hello\n" 2 1
cmp_case "sa\nhello\n" 2 1
cmp_case "hello\nsa\n" 2 1
cmp_case "SA\n" 2 1
cmp_case " sa\n" 2 1
cmp_case "sa \n" 2 1
cmp_case "sa\n\n" 2 1
cmp_case "\n" 2 1
cmp_case "\n\n" 1 2
cmp_case "sa" 2 1              # no trailing newline at EOF
cmp_case "sa\nsa" 2 1
cmp_case "sasb\n" 2 1
cmp_case "s\n" 2 1
cmp_case "ssa\n" 2 1
cmp_case "rrrr\n" 1 2 3
cmp_case "pa\n" 1 2 3          # pa with empty B
cmp_case "pb\npa\n" 1 2 3
cmp_case "pb\npb\npb\npa\npa\npa\n" 1 2 3
cmp_case "pb\nsa\npa\n" 2 1 3
cmp_case "pb\nsb\npa\n" 3 2 1
cmp_case "ra\n" 1                # single element
cmp_case "sa\n" 1
cmp_case "rra\n" 1
cmp_case "rb\nrrb\nsb\nrr\nrrr\nss\n" 1 2 3
cmp_case "rr\nrrr\n" 2 1 3
cmp_case "ra\nra\nra\n" 1 2 3
cmp_case "rra\nrra\nrra\n" 1 2 3
cmp_case "pb\nrb\nrrb\npa\n" 2 1
cmp_case "pb\npb\nss\npa\npa\n" 2 1 4 3
cmp_case "pb\npb\nrr\nrrr\npa\npa\n" 3 4 1 2

echo "== checker prints nothing extra (no debug lines) =="
out=$(printf "sa\n" | ./checker 2 1 2>/dev/null)
[ "$out" = "OK" ] || { echo "DIFF  stdout should be exactly OK, got: $out"; fail=1; }

echo "== random: push_swap | checker, every algo except medium =="
for f in "" --simple --complex --adaptive; do
  for n in 1 2 3 4 5 10 50 100 500; do
    for i in $(seq 20); do
      shuf -i 0-5000 -n $n > t
      r=$(./push_swap $f $(cat t) 2>/dev/null | ./checker $(cat t) 2>&1)
      [ "$r" = "OK" ] || { echo "KO  algo=[$f] n=$n  -> $r   (list saved in t)"; cp t "fail_${f#--}_$n"; fail=1; break; }
    done
  done
done

echo "== random with negatives and INT limits =="
for i in $(seq 30); do
  shuf -i -1000-1000 -n 30 > t
  echo 2147483647 >> t; echo -2147483648 >> t
  r=$(./push_swap $(cat t) 2>/dev/null | ./checker_linux $(cat t) 2>&1)
  [ "$r" = "OK" ] || { echo "KO  negatives/limits -> $r"; cp t fail_limits; fail=1; break; }
done

echo "== push_swap error handling =="
for a in "1 abc" "1 1" "2147483648" "1 -/" "" ; do
  e=$(./push_swap $a 2>&1 >/dev/null)
  o=$(./push_swap $a 2>/dev/null)
  echo "args=[$a]  stderr=[$e]  stdout=[$o]"
done
echo "(a bad input must show Error on stderr only, once. no args = nothing)"
echo "== already sorted / tiny: push_swap must print nothing =="
for a in "1" "1 2 3" "0 1 2 3 4 5"; do
  [ -z "$(./push_swap $a 2>/dev/null)" ] || { echo "push_swap printed moves for sorted [$a]"; fail=1; }
done

echo "== leaks and crashes =="
if command -v valgrind >/dev/null; then
  vg="valgrind --leak-check=full --show-leak-kinds=all --error-exitcode=42 -q"
  run_vg() { # $1 stdin, rest args
      local in="$1"; shift
      printf "$in" | $vg ./checker "$@" >/dev/null 2>vg.log
      [ $? -eq 42 ] && { echo "VALGRIND  args=[$*] stdin=[$in]"; head -8 vg.log; fail=1; }
  }
  run_vg "" 1 abc
  run_vg "" 1 2 2
  run_vg "" 2147483648
  run_vg "" "1 2 x"
  run_vg "" 3 2 1
  run_vg "sa\nrra\n" 3 2 1
  run_vg "sa\nhello\nra\n" 3 2 1
  run_vg "hello\n" 3 2 1
  run_vg "pb\npb\nrr\npa\npa\n" 3 2 1 4
  run_vg "sa" 2 1
  seq 1 200 | shuf > t
  ./push_swap $(cat t) 2>/dev/null > moves
  $vg ./checker $(cat t) < moves >/dev/null 2>vg.log
  [ $? -eq 42 ] && { echo "VALGRIND  200 numbers"; head -8 vg.log; fail=1; }
else
  echo "valgrind not installed: sudo apt install valgrind"
fi

echo "== crash checks =="
./checker 1 2 3 <&- >/dev/null 2>&1; echo "stdin closed: exit $? (should not be 139/134)"
./checker $(seq 1 5000) < /dev/null >/dev/null 2>&1; echo "5000 numbers: exit $?"

[ $fail -eq 0 ] && echo "ALL GOOD" || echo "SOME TESTS FAILED"
