target = test_v2

.PHONY:build clean pre_do

build: pre_do $(target)

pre_do:
	

$(target): pre_do test_v2.o
	g++ -g  test_v2.cpp ./libtdog.so -o $(target)

clean:
	rm -rf $(target)
	rm -rf *.o

	
