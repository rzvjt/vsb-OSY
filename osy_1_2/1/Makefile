EXEC = main
LIB = libcalc.a
SCT = soucet
SCN = soucin
PD = podil

$(EXEC): $(EXEC).o $(LIB).a
	gcc $^ -o $(EXEC)

$(EXEC).o: $(EXEC).c
	gcc -c $^ -o $@

$(LIB).a: $(SCT).o $(SCN).o $(PD).o
	ar rcs $@ $^

$(SCT).o: $(SCT).c
	gcc -c $^ -o $@ 

$(SCN).o: $(SCN).c
	gcc -c $^ -o $@ 

$(PD).o: $(PD).c
	gcc -c $^ -o $@ 

clean:
	rm -f *.o *.a $(EXEC)
