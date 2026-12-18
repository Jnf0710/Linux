.PHONY:all
all:tcpserver tcpclient

tcpserver: main.cc $(wildcard *.hpp) Makefile
	g++ -std=c++17 -o $@ $< -ljsoncpp

tcpclient: tcpclient.cc $(wildcard *.hpp) Makefile
	g++ -std=c++17 -o $@ $< -ljsoncpp

.PHONY:clean
clean:
	rm -f tcpserver tcpclient
