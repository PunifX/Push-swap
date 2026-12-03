#!/bin/bash
pass=0; fail=0; warn=0

ok()   { pass=$((pass+1)); }
bad()  { fail=$((fail+1)); echo "FAIL  $1"; [ -n "$2" ] && echo "        $2"; }

# compare my checker with checker_linux: stdin text, then args
cmp_case() {
    local input="$1"; shift
    local exp got
    exp=$(printf "$input" | ./checker_linux "$@" 2>&1)
    got=$(printf "$input" | ./checker "$@" 2>&1)
    if [ "$exp" = "$got" ]; then ok
    else bad "checker args=[$*] stdin=[$input]" "expected [$exp]  got [$got]"; fi
}

# hardcoded expectation
expect() {   # $1 = expected output, $2 = label, rest = command run through bash -c
    local want="$1" label="$2"; shift 2
    local got
    got=$(bash -c "$*" 2>&1)
    if [ "$got" = "$want" ]; then ok
    else bad "$label" "command: $*   expected [$want]  got [$got]"; fi
}

for f in checker push_swap checker_linux; do
    [ -x ./$f ] || { echo "missing ./$f (run make / make bonus, put checker_linux here)"; exit 1; }
done

echo "=== 1. checker: bad arguments (must match checker_linux) ==="
for a in "abc" "-/" "2147483648" "-2147483649" "99999999999999999999999" \
         "-" "+" "--" "3x" "1-2" "1+2" "--5" "+-5" "" "   " ; do
    cmp_case "" "$a"
done
cmp_case "" 1 abc
cmp_case "" 1 1
cmp_case "" 1 2 3 2
cmp_case "" 1 -
cmp_case "" 1 +
cmp_case "" 1 ""
cmp_case "" "" 1
cmp_case "" 0 -0
cmp_case "" 0 +0
cmp_case "" 007 7
cmp_case "" --simple 1 2
cmp_case "" 1 2 --bench

echo "=== 2. checker: valid arguments ==="
cmp_case "" -2147483648 2147483647
cmp_case "" +5 3
cmp_case "" "3 2 1"
cmp_case "" "  3   2  1  "
cmp_case "" 3 "2 1"
cmp_case "" 5
cmp_case "" 0
cmp_case "" 1 2 3
cmp_case "" 3 2 1
cmp_case ""                       # no args: nothing

echo "=== 3. checker: instructions ==="
for ins in "sa\n" "hello\n" "sa\nhello\n" "hello\nsa\n" "SA\n" " sa\n" "sa \n" \
           "sa\n\n" "\n" "\n\n" "sa" "sa\nsa" "sasb\n" "s\n" "ssa\n" "rrrr\n" \
           "pa\n" "pb\n" "pb\npa\n" "pb\nsb\npa\n" "rb\nrrb\nsb\n" "rr\nrrr\n" \
           "ss\n" "ra\nra\nra\n" "rra\nrra\nrra\n" ; do
    cmp_case "$ins" 2 1
    cmp_case "$ins" 1 2 3
    cmp_case "$ins" 3 2 1
done
cmp_case "ra\n" 1
cmp_case "sa\n" 1
cmp_case "rra\n" 1
cmp_case "pb\npb\nss\npa\npa\n" 2 1 4 3
cmp_case "pb\npb\nrr\nrrr\npa\npa\n" 3 4 1 2
cmp_case "pb\npb\npb\nsb\nrb\nrrb\nss\nrr\nrrr\npa\npa\npa\n" 5 4 3 2 1

echo "=== 4. checker: exact outputs ==="
expect "OK" "sa sorts 2 1"            'printf "sa\n" | ./checker 2 1'
expect "Error" "unknown instruction"  'printf "hello\n" | ./checker 2 1'
expect "OK" "stdout only OK (no debug)" 'printf "sa\n" | ./checker 2 1 2>/dev/null'
expect "" "Error goes to stderr"      './checker 1 abc 2>/dev/null'
expect "Error" "duplicate prints one Error" './checker 1 1'
expect "Error" "letters print one Error"    './checker 1 -/'
expect "OK" "INT_MIN accepted"        './checker -2147483648 </dev/null'

echo "=== 5. checker == checker_linux on random moves ==="
for i in $(seq 300); do
    seq 1 100 | shuf -n $((RANDOM % 15 + 1)) > t
    ops=$(for k in $(seq $((RANDOM % 40))); do
        echo -e "sa\nsb\nss\npa\npb\nra\nrb\nrr\nrra\nrrb\nrrr" | shuf -n 1; done)
    a=$(echo "$ops" | ./checker_linux $(cat t) 2>&1)
    b=$(echo "$ops" | ./checker $(cat t) 2>&1)
    if [ "$a" = "$b" ]; then ok
    else bad "random moves differ" "linux=[$a] mine=[$b]  (saved fail_t / fail_ops)"; cp t fail_t; echo "$ops" > fail_ops; fi
done

echo "=== 6. push_swap: errors and trivial inputs ==="
for a in "1 abc" "1 1" "2147483648" "1 -/" "-" "" "1 \"\""; do
    out=$(eval ./push_swap $a 2>/dev/null)
    err=$(eval ./push_swap $a 2>&1 >/dev/null)
    if [ "$a" = "" ]; then
        { [ -z "$out" ] && [ -z "$err" ] && ok; } || bad "push_swap no args" "out=[$out] err=[$err]"
    else
        { [ -z "$out" ] && [ "$err" = "Error" ] && ok; } || bad "push_swap $a" "stdout=[$out] stderr=[$err] (want empty / Error)"
    fi
done
for a in "1" "1 2 3" "0 1 2 3 4 5" "-5 -1 0 3"; do
    [ -z "$(./push_swap $a 2>&1)" ] && ok || bad "push_swap sorted input [$a] must print nothing"
done
cmp_ps() { # push_swap with INT limits
    seq -1000 1000 | shuf -n 30 > t; echo 2147483647 >> t; echo -2147483648 >> t
    r=$(./push_swap --complex $(cat t) | ./checker_linux $(cat t) 2>&1)
    [ "$r" = "OK" ] && ok || bad "push_swap with INT_MIN/INT_MAX" "got [$r]"
}
for i in 1 2 3 4 5; do cmp_ps; done

echo "=== 7. sorting: simple and complex must always be OK ==="
for f in --simple --complex; do
  for n in 1 2 3 4 5 6 10 50 100 200 500; do
    for i in 1 2 3 4 5; do
      seq -3000 3000 | shuf -n $n > t
      r=$(./push_swap $f $(cat t) | ./checker $(cat t) 2>&1)
      [ "$r" = "OK" ] && ok || { bad "$f n=$n" "got [$r]"; cp t "fail_${f#--}_$n"; break; }
    done
  done
done
echo "--- default and --adaptive (WARN only: they may pick your friend's medium) ---"
for f in "" --adaptive; do
  for n in 5 10 50 100 200 500; do
    seq 1 5000 | shuf -n $n > t
    r=$(./push_swap $f $(cat t) | ./checker $(cat t) 2>&1)
    [ "$r" = "OK" ] && ok || { warn=$((warn+1)); echo "WARN  algo=[$f] n=$n got [$r]"; }
  done
done

echo "=== 8. leaks / invalid memory (valgrind) ==="
if command -v valgrind >/dev/null; then
  vg() {  # $1 stdin, rest args
      local in="$1"; shift
      printf "$in" | valgrind --leak-check=full --show-leak-kinds=all --error-exitcode=42 -q ./checker "$@" >/dev/null 2>vg.log
      [ $? -eq 42 ] && bad "valgrind args=[$*] stdin=[$in]" "$(head -4 vg.log | tr '\n' ' ')" || ok
  }
  vg "" 1 abc;  vg "" 1 2 2;  vg "" 2147483648;  vg "" "1 2 x";  vg "" "";  vg "" 1 ""
  vg "" 3 2 1;  vg "" 1 2 3
  vg "sa\nrra\n" 3 2 1
  vg "hello\n" 3 2 1
  vg "sa\nhello\nra\n" 3 2 1
  vg "sa" 2 1
  vg "pb\npb\nrr\npa\npa\n" 3 2 1 4
  seq 1 300 | shuf > t
  ./push_swap --complex $(cat t) > moves
  valgrind --leak-check=full --error-exitcode=42 -q ./checker $(cat t) < moves >/dev/null 2>vg.log
  [ $? -eq 42 ] && bad "valgrind 300 numbers" "$(head -4 vg.log | tr '\n' ' ')" || ok
  valgrind --leak-check=full --error-exitcode=42 -q ./push_swap --complex $(cat t) >/dev/null 2>vg.log
  [ $? -eq 42 ] && bad "valgrind push_swap 300 numbers" "$(head -4 vg.log | tr '\n' ' ')" || ok
else
  echo "valgrind not installed: sudo apt install valgrind"
fi

echo "=== 9. crashes ==="
./checker 1 2 3 <&- >/dev/null 2>&1; c=$?
[ $c -lt 128 ] && ok || bad "checker with stdin closed crashed (exit $c)"
./checker $(seq 1 5000) </dev/null >/dev/null 2>&1; c=$?
[ $c -lt 128 ] && ok || bad "checker 5000 numbers crashed (exit $c)"

echo
echo "PASS: $pass   FAIL: $fail   WARN (medium): $warn"
[ $fail -eq 0 ] && echo "ALL GOOD" || echo "SOME TESTS FAILED"

#./checker -1 0 </dev/null        # KO (valid input, unsorted)
#./checker 0 -1 </dev/null        # OK
#printf "sa\n" | ./checker 0 -1   # KO
#printf "sa\n" | ./checker -1 -2  # OK