

cacheSim: cacheSim.cpp cache.cpp LXCache.cpp way.cpp
	g++ -std=c++11 -o cacheSim cacheSim.cpp cache.cpp LXCache.cpp way.cpp

.PHONY: clean
clean:
	rm -f *.o
	rm -f cacheSim
