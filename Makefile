.PHONY: all clean

all:
	$(MAKE) -C cpp -f Makefile.txt
	@cmp -s cpp/dbms dbms || cp cpp/dbms dbms

clean:
	$(MAKE) -C cpp -f Makefile.txt clean
	$(RM) dbms
