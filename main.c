#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdint.h>

#define MAX_LEN_BUFFER 512

char hash_entrada_de_usuario_original[MAX_LEN_BUFFER];
char hash_entrada_de_usuario_descargado[MAX_LEN_BUFFER];

int len_completa = 0;

int offset = 0;

void verificar_hash(char* original, char* descargado) {
	size_t original_len = strlen(original);
	size_t descargado_len = strlen(descargado);
	
	if (original_len == descargado_len) {
		// Segunda verificación
		printf("LOG: { HASH OFICIAL LONGITUD: %i }\n{ HASH DESCARGADO LONGITUD: %i }", original_len, descargado_len);
		len_completa = original_len;
		for (int i = 0; i < len_completa; i++) {						
			// Iterar sobre cada carácter del hash (FUNCIÓN IMPORTANTE)
			if (original[i] == descargado[i] /* && offset == len_completa */) {
				// HASH CORRECTO
				offset++; // Aumentar el offset
							
			} else {
				// HASH INCORRECTO
				printf("\n\nHASH INCORRECTO, LOS HASH NO COINCIDEN");
				printf("{ Posicion: %i	|	Caracter en hash oficial: %c 	|	Caracter en hash descargado: %c }\n", offset, original[offset], descargado[offset]);
				offset = 0;
				break;
			}
		}
		
	} else {
		// No funcionó la primera verificación
		printf("HASH INCORRECTO, LA LONGITUD DE LOS HASH NO COINCIDEN\n{ HASH OFICIAL LONGITUD: %i }\n{ HASH DESCARGADO LONGITUD: %i }", original_len, descargado_len);
		exit(1);
	}
	
	if (offset == len_completa) {
		printf("\n\nHAS CORRECTO");
		exit(0);
	}
		
}

int main() {
	
	printf("Introduce el hash del programa: ");
	scanf("%s", hash_entrada_de_usuario_descargado);
	
	printf("Introduce el hash original de la página web oficial: ");
	scanf("%s", hash_entrada_de_usuario_original);
	
	verificar_hash(hash_entrada_de_usuario_original, hash_entrada_de_usuario_descargado);
	
	return 0;
	
}
