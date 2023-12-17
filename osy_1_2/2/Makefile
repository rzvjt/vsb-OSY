EXEC = main


$(EXEC)-soucet: soucet  
	gcc -L./SOUCET $(EXEC).c -losycalc -o $(EXEC)

$(EXEC)-soucin: soucin
	gcc -L./SOUCIN $(EXEC).c -losycalc -o $(EXEC)

soucet:
	gcc -shared -o SOUCET/libosycalc.so -fPIC SOUCET/osycalc.c

soucin:
	gcc -shared -o SOUCIN/libosycalc.so -fPIC SOUCIN/osycalc.c

clean:
	rm -f $(EXEC) SOUCET/*.so SOUCIN/*.so

switch-soucin:
	export LD_LIBRARY_PATH=/home/fei/rez0125/Desktop/OSY/2/SOUCIN

switch-soucet:
	LD_LIBRARY_PATH=/home/fei/rez0125/Desktop/OSY/2/SOUCET
	export LD_LIBRARY_PATH
