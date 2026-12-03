# Minecraft-CG — Semana 11: C/OpenGL/FreeGLUT + miniaudio
CC ?= gcc
CFLAGS ?= -O2 -std=c11 -Wall -Wextra
ifeq ($(OS),Windows_NT)
  TARGET = mine.exe
  LIBS = -lglew32 -lfreeglut -lopengl32 -lglu32 -lwinmm -lole32 -luuid -lws2_32 -ladvapi32 -lm
else
  TARGET = mine
  LIBS = -lGLEW -lGL -lGLU -lglut -lm -pthread -ldl
endif
.PHONY: all run clean deps
ifeq ($(SEM_AUDIO),1)
  TARGET := $(patsubst %.exe,%-noaudio.exe,$(TARGET))
  ifneq ($(OS),Windows_NT)
    TARGET := mine-noaudio
  endif
  CFLAGS += -DS11_SEM_AUDIO
  AUDIO_DEP = semana11_audio_silencioso.h
else
  AUDIO_DEP = miniaudio.h
endif
all: $(TARGET)
$(TARGET): mine.c semana11_fx.c semana11_fx.h $(AUDIO_DEP)
	$(CC) $(CFLAGS) mine.c semana11_fx.c -o $@ $(LIBS)
miniaudio.h: OBTER_MINIAUDIO.sh
	bash OBTER_MINIAUDIO.sh

run: $(TARGET)
	./$(TARGET)
clean:
	rm -f mine mine.exe mine-noaudio mine-noaudio.exe teste-s11-visual

.PHONY: run-noaudio
run-noaudio:
	$(MAKE) SEM_AUDIO=1 run

# Teste visual nativo: contexto OpenGL real, sem áudio. Não altera o jogo.
.PHONY: test-visual test-logic
test-visual: 
	$(CC) $(CFLAGS) -DS11_SEM_AUDIO testes/TESTAR_JOGO_NATIVO.c semana11_fx.c -o teste-s11-visual $(LIBS)
	./teste-s11-visual
test-logic:
	python3 testes/TESTAR_PARTICULAS.py
	python3 testes/TESTAR_DANO_MORTE.py
	python3 VERIFICAR_ARQUIVOS.py
