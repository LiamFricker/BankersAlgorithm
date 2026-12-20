EXEC=a.out

CC=g++
CFLAGS=-std=c++98 -I.

TARGET_TEST = a.out
SRCS_TEST = Bankers_Algorithm.cpp
OBJS_TEST = $(SRCS_TEST:.cpp=.o)

all: $(TARGET_TEST) symlink

%.o: %.cpp
	$(CC) -c $< $(CFLAGS)

$(TARGET_TEST): $(OBJS_TEST)
	$(CC) $(CFLAGS) -o $(TARGET_TEST) $(OBJS_TEST)

symlink:$(TARGET_TEST) 
	ln -sf $(TARGET_TEST) ./p2_exec

.PHONY: all clean test symlink
clean:
	rm -rf ./${EXEC}
	rm -rf ./*.o
test: $(TARGET_TEST) 
	./$(TARGET_TEST)
	