RAYLIB_PATH=/home/moritz/repos/raylib
EMSDK_PATH=/home/moritz/repos/emsdk

main.o: main.c
	emcc \
		-o main.html main.c \
		-Os -Wall \
		$(RAYLIB_PATH)/src/libraylib.web.a \
		-I $(RAYLIB_PATH)/src \
		-L $(RAYLIB_PATH)/src \
		-L $(EMSDK_PATH)/upstream/emscripten/system/include \
		--shell-file ~/repos/raylib/src/minshell.html \
		-s USE_GLFW=3 \
		-s ASYNCIFY \
		-s MAX_WEBGL_VERSION=2 \
		-DPLATFORM_WEB
