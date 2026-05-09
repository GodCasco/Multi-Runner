CC = gcc
CFLAGS = -Wall -g -Iinclude
LDFLAGS =

all: folders controller runner

controller: bin/controller
runner: bin/runner

folders:
	@mkdir -p src include obj bin tmp

bin/controller: obj/controller.o obj/utils.o
	$(CC) $(LDFLAGS) $^ -o $@

bin/runner: obj/runner.o obj/utils.o obj/validacoes.o obj/parser.o obj/execute.o
	$(CC) $(LDFLAGS) $^ -o $@

obj/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f obj/* tmp/* bin/*

testes:
	chmod +x scripts/testes.sh scripts/testeCmdMistos.sh scripts/testeJusticaFCFS.sh scripts/testeJusticaRR.sh
	./scripts/testes.sh

teste_mistos:
	chmod +x scripts/testeCmdMistos.sh
	./scripts/testeCmdMistos.sh

teste_justica_rr:
	chmod +x scripts/testeJusticaRR.sh
	./scripts/testeJusticaRR.sh

teste_justica_fcfs:
	chmod +x scripts/testeJusticaFCFS.sh
	./scripts/testeJusticaFCFS.sh