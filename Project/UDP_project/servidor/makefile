# variables
INCLUDES =
SOURCES = udp_projeto.c
OBJFILES = udp_projeto.o
EXEC = udp_projeto
#Compilation parameters
CP = -Wall -Wextra
# regras de sufixo
.SUFFIXES : .c .o
# transform .c into .o ; $< -- filename
.c.o:
	gcc -g ${CP} -c $<
# main program
${EXEC}: ${OBJFILES}
	gcc -g ${CP} -o ${EXEC} ${OBJFILES}
${OBJFILES}: ${SOURCES} ${INCLUDES}
# run the program
run: ${EXEC}
	./${EXEC}
#keep only the source files
clean:
	rm ${OBJFILES} ${EXEC}