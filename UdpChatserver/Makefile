.PHONY:all
all: udpserver udpclient
udpserver:udpserver.cc
	g++ -o $@ $^ -std=c++17
udpclient:udpclient.cc
	g++ -o $@ $^ -std=c++17
.PHONY:clean
clean:
	rm -f udpserver udpclient
	
