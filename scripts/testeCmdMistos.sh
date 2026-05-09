POLICY=${1:-RR}
PARALLEL=${2:-1}

echo "Teste comandos mistos | Política: $POLICY | Paralelismo: $PARALLEL"

rm -f tmp/log.txt tmp/out.txt
./bin/controller $PARALLEL $POLICY &
sleep 0.5

./bin/runner -e 1 "echo hello world" &
./bin/runner -e 2 "ls src" &
./bin/runner -e 3 "sleep 1" &
./bin/runner -e 1 "ls src | wc -l" &
./bin/runner -e 2 "echo teste > tmp/out.txt" &
./bin/runner -e 3 "sleep 1" &
./bin/runner -e 1 "ls include" &
./bin/runner -e 2 "sleep 1" &
./bin/runner -e 3 "ls src | wc -l" &
./bin/runner -e 1 "echo fim > tmp/out2.txt" &
./bin/runner -e 2 "ls bin" &
./bin/runner -e 3 "sleep 1" &

./bin/runner -s