# Makefile for Prospector-LLVM profiling

CC        = llvm-gcc
CXX       = llvm-g++
FLAGS     = -emit-llvm -c
OUTPUTDIR =  output

output: cfiles cppfiles
	mkdir -p $(OUTPUTDIR)
	mv *.o $(OUTPUTDIR)

cppfiles:
	$(CXX) $(FLAGS) *.cpp

cfiles:
	$(CC) $(FLAGS) *.c

clean:
	rm -rf *.ll *.bc *~ *.o *.s a.out *.csv $(OUTPUTDIR)

