# Testes da Semana 11

- `make test-logic`: verifica sintaxe usando declarações simuladas, formato dos WAV e propriedades das partículas.
- `make test-visual`: compila o teste com OpenGL/GLUT/GLEW reais (modo silencioso) e verifica eventos do jogo em um contexto gráfico. Requer os cabeçalhos de desenvolvimento e uma sessão gráfica.
- `bash INSTALAR_E_EXECUTAR_LINUX.sh`: execução normal com miniaudio.

O teste local deste pacote utilizou bibliotecas GL reais do sistema e declarações ABI locais devido à ausência de cabeçalhos de desenvolvimento. Não foi utilizado dispositivo de áudio. Os resultados estão em `RESULTADOS.txt`.
