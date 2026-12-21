#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>

void crear_archivo(){

    //abrimos el archivo calificaciones.txt y con w se crea o se sobrescribe el contenido del archivo
    FILE *archivo= fopen("calificaciones.txt","w");

    if(archivo != NULL){
        fputs("Matias Rocha, 6.0\n", archivo);
        fputs("Miguel Rocha, 6.0\n", archivo);
        fputs("Camilo Velazquez, 6.0\n", archivo);
        fputs("Joaquin Gonzalez, 7.909999\n", archivo);
        fputs("Alonso Duarte, 3.4\n", archivo);
        fputs("Cristofer Leiva, 5.6\n", archivo);
        fputs("Benjamin Rojas, 4.5\n", archivo);
        fputs("Eladio Castro, 4.8\n", archivo);
        fputs("Dagoberto Martinez, 4.2\n", archivo);
        fputs("Carlos Saavedra, 6.7\n", archivo);
        fputs("Benjamin Nogales, 3.5\n", archivo);
        fputs("Roberto Soto, 1.5\n", archivo);
        fputs("Emilia Orellana, 7.0\n", archivo);
        fputs("Camila Cardenas, 2.4\n", archivo);
        fputs("Martina Vera, 5.3\n", archivo);
        fputs("Diego Silva, 4.8\n", archivo);
        fclose(archivo);
            
    }else{
        printf("no se pudo crear el archivo");
    }

  
}

void crear_carpeta(){

    if(mkdir("respaldo calificaciones", 0755)== 0){
        printf("se creo la carpeta con exito\n");

    }else{
        perror("no se creo la carpeta\n");
    }
}

void crear_respaldo(){
    //abrimos el archivo de calificaciones.txt en modo de lectuar binaria, asi se puede leer el contenido del archivo txt y se pueda copiar.
    FILE * archivo = fopen("calificaciones.txt", "rb");
    //hacemos lo mismo para escribir de forma binaria.
    FILE * archivo_respaldo = fopen("respaldo calificaciones/respCalificaciones.txt", "wb");

    //declaramos buffer para almacenar temporalmente los datos que se leeran y copiaran posteriormente al respaldo
    char buffer[1024];
    size_t cant;
    int correcto = 1;

    if(archivo == NULL || archivo_respaldo == NULL) {
        perror("Error al abrir los archivos");

        if(archivo != NULL) fclose(archivo);
        if(archivo_respaldo != NULL) fclose(archivo_respaldo);
        return;
    }

    while((cant = fread(buffer, 1, sizeof(buffer), archivo))>0) {
        if (fwrite(buffer, 1, cant, archivo_respaldo) != cant) {
            perror("no se pudo escribir el respaldo");
            correcto = 0;
            break;
        }
    }
    
    if(ferror(archivo)) {
        printf("no se puede leer el archivo original\n");
        correcto = 0;
        
    }

    if(fclose(archivo) !=0){
        perror("Ocurrio un error al cerrar el archivo original");
        correcto = 0;
    }

    if(fclose(archivo_respaldo)!=0){
        perror("Ocurrio un error al cerrar el archivo de respaldo");
        correcto = 0;
    }

    if(correcto==1){
        printf("se realizo el respaldo con exito\n");
    }else{
        printf("no se pudo realizar el respaldo\n");
    }

 
}

void restaurar(){

    FILE * archivo_respaldo = fopen("respaldo calificaciones/respCalificaciones.txt", "rb");
    FILE * archivo_restaurado = fopen("calificacionesRest.txt", "wb");

    char buffer[1024];
    size_t cant;
    int correcto = 1;
    int car1, car2;

    if(archivo_respaldo == NULL || archivo_restaurado == NULL){
        perror("error al abrir los archivos");

        if(archivo_respaldo != NULL) fclose(archivo_respaldo);
        if(archivo_restaurado != NULL) fclose(archivo_restaurado);
        return;
    }

    while((cant = fread(buffer, 1, sizeof(buffer), archivo_respaldo))> 0){
        if(fwrite(buffer, 1, cant, archivo_restaurado) != cant){
            perror("No se pudo transcribir al archivo restaurado");
            correcto = 0;
            break;
        }
    }

    if(ferror(archivo_respaldo)){
        perror("Ocurrio un error al leer el respaldo");
        correcto = 0;
    }
    if(fclose(archivo_respaldo) !=0){
        perror("error al cerrar el archivo");
        correcto = 0;
    }

    if(fclose(archivo_restaurado) != 0){
        perror("error al cerrar el archivo restaurado");
        correcto = 0;
    }

    if(correcto == 1){

        FILE *comparar_archivo_resp = fopen("respaldo calificaciones/respCalificaciones.txt", "rb");
        FILE *comparar_archivo_rest = fopen("calificacionesRest.txt", "rb");

        if(comparar_archivo_resp == NULL || comparar_archivo_rest == NULL){
            perror("error al abrir los archivos");

            correcto = 0;
        }else{
            while(1){
                car1 = fgetc(comparar_archivo_resp);
                car2 = fgetc(comparar_archivo_rest);
            
                if(car1 != car2){
                    printf("los archivos son diferentes");
                    correcto = 0;
                    break;
                }
                if(car1 == EOF && car2 == EOF){
                    printf("los archivos son iguales");
                    break;
                }
            }

            if(comparar_archivo_resp != NULL) fclose(comparar_archivo_resp);
            if(comparar_archivo_rest != NULL) fclose(comparar_archivo_rest);
        }

        if(correcto == 1){
            if(rename("calificacionesRest.txt", "calificaciones.txt")==0){
                printf("se pudo restaurar el archivo correctamente");

            }else{
                perror("no se pudo restaurar el archivo");
            }
        }



    }

}

void consulta(){
    struct stat informacion;

    if(stat("calificaciones.txt", &informacion)==0){
        printf("informacion obtenida\n");
        printf("Permisos: %o\n", informacion.st_mode & 0777);
        printf("Tamaño: %ld bytes\n", (long)informacion.st_size);

    }else{
        perror("error al obtener la informacion");
    }
}

void modificar_permisos(){
    if(chmod("calificaciones.txt", 0640)== 0){
        printf("se realizo la modificacion\n");
    }else{
        perror("no se pudo hacer la modificacion\n");
    }
}

int main() {
    crear_archivo();
    crear_carpeta();
    crear_respaldo();
    consulta();
    modificar_permisos();
    consulta();
    return 0;
}