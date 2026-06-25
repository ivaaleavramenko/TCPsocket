OBJS =  TCPSocket.o \
	HTTP.o \
	server.o \
	client.o

PROGS = server \
	client

server: server.o TCPSocket.o HTTP.o
	$(CXX) $(LDFLAGS) -o $@ $^

client: client.o TCPSocket.o
	$(CXX) $(LDFLAGS) -o $@ $^

.PHONY: clean
clean:
	$(RM) $(OBJS)

.PHONY: distclean
distclean: clean
	$(RM) $(PROGS)

