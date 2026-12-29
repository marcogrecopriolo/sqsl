#!/bin/sh
#	delimident.sh - run delimident.sqsl with DELIMIDENT=1
rm -f delimident.err delimident.res
DELIMIDENT=1 ./cli delimident.sqsl > delimident.res
tr -d '\r' < delimident.out > delimident.out.tmp
tr -d '\r' < delimident.res > delimident.res.tmp
diff delimident.out.tmp delimident.res.tmp > delimident.err
rm -f delimident.out.tmp delimident.res.tmp
if test -s delimident.err
then
    exit 1
else
    rm -f delimident.err
    exit 0
fi
