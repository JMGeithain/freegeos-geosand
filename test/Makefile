# Pruefstand fuer GeoSand
all: solve
levels_gen.h: ../GeoSand/slevels.goh mklevels.py
	python3 mklevels.py
solve: solve.c ../GeoSand/slogic.h levels_gen.h
	gcc -O2 -Wall -o solve solve.c
solve_q: solve.c ../GeoSand/slogic.h
	gcc -O2 -Wall -DNO_LEVELS -o solve_q solve.c
test: solve
	./solve
clean:
	rm -f solve solve_q levels_gen.h
