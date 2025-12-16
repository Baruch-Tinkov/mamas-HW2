

cacheSim: cacheSim.cpp cache.cpp LXCache.cpp way.cpp
	g++ -g -Wall -Wextra -O0 -o cacheSim cacheSim.cpp cache.cpp LXCache.cpp way.cpp

.PHONY: clean
clean:
	rm -f *.o
	rm -f cacheSim
