#!/bin/sh
set -e
cd "$(dirname "$0")"
cc -O2 -o /tmp/erdos593_census code/census.c
c++ -O2 -o /tmp/erdos593_census2 code/census2.cpp
for n in 0 1 2 3 4 5 6 7 8 9 10; do /tmp/erdos593_census $n; done > /tmp/erdos593_census.log
cat /tmp/erdos593_census.log
python3 - <<'PY'
import json,re
claimed=json.load(open("data/claimed.json"))
log=open("/tmp/erdos593_census.log").read()
for n in range(11):
    m=re.search(rf"^n={n} total=(\d+).*?by_m:([^\n]*)\nby_support:([^\n]*)",log,re.M)
    assert m, n
    assert int(m.group(1))==claimed["totals"][str(n)], n
    assert {k:int(v) for k,v in re.findall(r"(\d+):(\d+)",m.group(2))}==claimed["by_m"][str(n)], n
    assert {k:int(v) for k,v in re.findall(r"(\d+):(\d+)",m.group(3))}==claimed["by_support"][str(n)], n
print("census.c matches claimed.json n=0..10")
PY
/tmp/erdos593_census2 9
/tmp/erdos593_census2 10
python3 code/verify.py
echo "ALL PASS"
