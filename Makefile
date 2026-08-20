main:
	echo "[CXX] main application"
	g++ -std=c++20 pool.cpp -o pool

clean:
	rm pool
