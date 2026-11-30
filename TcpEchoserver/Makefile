.PHONY:all
all: tcpserver tcpclient
tcpserver:tcpserver.cc
	g++ -o $@ $^ -std=c++17
tcpclient:tcpclient.cc
	g++ -o $@ $^ -std=c++17
.PHONY:clean
clean:
	rm -f tcpserver tcpclient
	
