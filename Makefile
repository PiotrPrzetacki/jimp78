CC = cl
CFLAGS = /nologo /W3 /EHsc

BUILD_DIR = build

OBJS = $(BUILD_DIR)\main.obj $(BUILD_DIR)\index.obj $(BUILD_DIR)\sort.obj $(BUILD_DIR)\array_list.obj

all: $(BUILD_DIR) $(BUILD_DIR)\a.exe

$(BUILD_DIR)\a.exe: $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) /Fe:$(BUILD_DIR)\a.exe

$(BUILD_DIR)\main.obj: main.c index.h sort.h
	$(CC) $(CFLAGS) /c main.c /Fo:$(BUILD_DIR)\main.obj

$(BUILD_DIR)\index.obj: index.c index.h array_list.h
	$(CC) $(CFLAGS) /c index.c /Fo:$(BUILD_DIR)\index.obj

$(BUILD_DIR)\sort.obj: sort.c sort.h index.h
	$(CC) $(CFLAGS) /c sort.c /Fo:$(BUILD_DIR)\sort.obj

$(BUILD_DIR)\array_list.obj: array_list.c array_list.h
	$(CC) $(CFLAGS) /c array_list.c /Fo:$(BUILD_DIR)\array_list.obj

$(BUILD_DIR):
	if not exist $(BUILD_DIR) mkdir $(BUILD_DIR)

clean:
	if exist $(BUILD_DIR) rmdir /s /q $(BUILD_DIR)
