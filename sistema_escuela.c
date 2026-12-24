
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>

void crear_archivo(){

    struct stat informacion;

    // Comprobamos si el archivo ya existe para no sobrescribirlo
    if(stat("calificaciones.txt", &informacion) == 0){
        printf("El archivo ya existe, se utilizara el existente\n");
        return;
    }

    // Abrimos el archivo calificaciones.txt y con w se crea el archivo
    FILE *archivo = fopen("calificaciones.txt", "w");

    if(archivo != NULL){
        // agregamos nombres y notas de ejemplo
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

        // revisamos el cierre para confirmar que todo se guardo correctamente
        if(fclose(archivo) == 0){
            printf("Archivo creado correctamente\n");
        }else{
            printf("Error al cerrar el archivo\n");
        }

    }else{
        printf("No se pudo crear el archivo\n");
    }
}

void crear_carpeta(){

    // Creamos la carpeta con permisos 0700
    if(mkdir("respaldo calificaciones", 0700) == 0){
        printf("Se creo la carpeta con exito\n");
    }else{
        // Si ya existe, modificamos sus permisos
        if(chmod("respaldo calificaciones", 0700) == 0){
            printf("La carpeta ya existia, se actualizaron sus permisos\n");
        }else{
            printf("No se pudo crear o modificar la carpeta\n");
        }
    }
}

void crear_respaldo(){

    // Abrimos el archivo original en modo lectura binaria
    FILE *archivo = fopen("calificaciones.txt", "rb");

    // Abrimos el archivo de respaldo en modo escritura binaria
    FILE *archivo_respaldo = fopen("respaldo calificaciones/respCalificaciones.txt", "wb");

    // Buffer para almacenar temporalmente los datos
    char buffer[1024];
    size_t cant;
    int correcto = 1;

    if(archivo == NULL || archivo_respaldo == NULL){
        printf("Error al abrir los archivos\n");

        if(archivo != NULL) fclose(archivo);
        if(archivo_respaldo != NULL) fclose(archivo_respaldo);
        return;
    }

    // copiamos los datos por bloques hasta el final
    while((cant = fread(buffer, 1, sizeof(buffer), archivo)) > 0){

        if(fwrite(buffer, 1, cant, archivo_respaldo) != cant){
            printf("No se pudo escribir el respaldo\n");
            correcto = 0;
            break;
        }
    }

    // comprobamos si hubo algun error al leer o cerrar
    if(ferror(archivo)){
        printf("No se puede leer el archivo original\n");
        correcto = 0;
    }

    if(fclose(archivo) != 0){
        printf("Ocurrio un error al cerrar el archivo original\n");
        correcto = 0;
    }

    if(fclose(archivo_respaldo) != 0){
        printf("Ocurrio un error al cerrar el archivo de respaldo\n");
        correcto = 0;
    }

    if(correcto == 1){
        // Aplicamos permisos 0600 al respaldo
        if(chmod("respaldo calificaciones/respCalificaciones.txt", 0600) == 0){
            printf("Se realizo el respaldo con exito\n");
        }else{
            printf("El respaldo se creo, pero no se pudieron modificar sus permisos\n");
        }
    }else{
        printf("No se pudo realizar el respaldo\n");
    }
}

void restaurar(){

    // abrimos el respaldo y creamos un archivo temporal para no perder el original
    FILE *archivo_respaldo = fopen("respaldo calificaciones/respCalificaciones.txt", "rb");
    FILE *archivo_restaurado = fopen("calificacionesRest.txt", "wb");

    char buffer[1024];
    size_t cant;
    int correcto = 1;
    int car1, car2;

    if(archivo_respaldo == NULL || archivo_restaurado == NULL){
        printf("Error al abrir los archivos\n");

        if(archivo_respaldo != NULL) fclose(archivo_respaldo);
        if(archivo_restaurado != NULL) fclose(archivo_restaurado);
        return;
    }

    // copiamos el respaldo al archivo temporal
    while((cant = fread(buffer, 1, sizeof(buffer), archivo_respaldo)) > 0){

        if(fwrite(buffer, 1, cant, archivo_restaurado) != cant){
            printf("No se pudo transcribir al archivo restaurado\n");
            correcto = 0;
            break;
        }
    }

    if(ferror(archivo_respaldo)){
        printf("Ocurrio un error al leer el respaldo\n");
        correcto = 0;
    }

    if(fclose(archivo_respaldo) != 0){
        printf("Error al cerrar el archivo de respaldo\n");
        correcto = 0;
    }

    if(fclose(archivo_restaurado) != 0){
        printf("Error al cerrar el archivo restaurado\n");
        correcto = 0;
    }

    // comparamos ambos archivos caracter por caracter
    if(correcto == 1){

        FILE *comparar_archivo_resp = fopen("respaldo calificaciones/respCalificaciones.txt", "rb");
        FILE *comparar_archivo_rest = fopen("calificacionesRest.txt", "rb");

        if(comparar_archivo_resp == NULL || comparar_archivo_rest == NULL){

            printf("Error al abrir los archivos para comparar\n");
            correcto = 0;

            if(comparar_archivo_resp != NULL) fclose(comparar_archivo_resp);
            if(comparar_archivo_rest != NULL) fclose(comparar_archivo_rest);

        }else{

            while(1){

                car1 = fgetc(comparar_archivo_resp);
                car2 = fgetc(comparar_archivo_rest);

                if(car1 != car2){
                    printf("Los archivos son diferentes\n");
                    correcto = 0;
                    break;
                }

                if(car1 == EOF && car2 == EOF){
                    printf("Los archivos son iguales\n");
                    break;
                }
            }

            if(ferror(comparar_archivo_resp) || ferror(comparar_archivo_rest)){
                printf("Error al comparar los archivos\n");
                correcto = 0;
            }

            if(fclose(comparar_archivo_resp) != 0){
                printf("Error al cerrar el archivo de respaldo\n");
                correcto = 0;
            }

            if(fclose(comparar_archivo_rest) != 0){
                printf("Error al cerrar el archivo restaurado\n");
                correcto = 0;
            }
        }

        // si son iguales reemplazamos el archivo original
        if(correcto == 1){

            if(rename("calificacionesRest.txt", "calificaciones.txt") == 0){

                // Aplicamos nuevamente los permisos 0600
                if(chmod("calificaciones.txt", 0600) == 0){
                    printf("Se pudo restaurar el archivo correctamente\n");
                }else{
                    printf("El archivo se restauro, pero no se pudieron modificar sus permisos\n");
                }

            }else{
                printf("No se pudo restaurar el archivo\n");
            }
        }
    }
}

void consulta(){

    struct stat informacion;

    // se utiliza stat para obtener los permisos y el tamaño del archivo
    if(stat("calificaciones.txt", &informacion) == 0){

        printf("informacion obtenida correctamente\n");

        // mostraremos los permisos en formato octal ya que linux representa los permisos mediante numeros del 0 al 7
        printf("permisos: %03o\n", informacion.st_mode & 0777);

        // primero comprobamos los permisos del propietario
        printf("permisos del propietario:\n");

        //usamos s_irusr porque representa el permiso de lectura del propietario
        if(informacion.st_mode & S_IRUSR){
            printf("permiso de lectura: si\n");
        }else{
            printf("permiso de lectura: no\n");
        }

        //usamos s_iwusr porque representa el permiso de escritura del propietario
        if(informacion.st_mode & S_IWUSR){
            printf("permiso de escritura: Si\n");
        }else{
            printf("permiso de escritura: No\n");
        }

        // ahora comprobamos los permisos del grupo
        printf("Permisos del grupo:\n");

         //usamos s_irgrp porque representa el permiso de lectura del grupo
        if(informacion.st_mode & S_IRGRP){
            printf("permiso de lectura: si\n");
        }else{
            printf("permiso de lectura: No\n");
        }

        //usamos s_iwgrp porque representa el permiso de escritura del grupo
        if(informacion.st_mode & S_IWGRP){
            printf("permiso de escritura: si\n");
        }else{
            printf("permiso de escritura: no\n");
        }

        // finalmente comprobamos los permisos de otros usuarios
        printf("Permisos de otros usuarios:\n");

        //usamos s_iroth porque representa el permiso de lectura del usuario
        if(informacion.st_mode & S_IROTH){
            printf("escritura de lectura: si\n");
        }else{
            printf("escritura de lectura: no\n");
        }

        //usamos s_iwoth porque representa el permiso de escritura del usuario
        if(informacion.st_mode & S_IWOTH){
            printf("permiso de escritura: si\n");
        }else{
            printf("permiso de escritura: no\n");
        }

        // mostraremos el tamaño del archivo en bytes
        printf("tamaño: %ld bytes\n", (long)informacion.st_size);

    }else{
        printf("hubo un error al obtener la informacion del archivo\n");
    }
}

// cambiamos los permisos a 0600 para que solo el propietario pueda leer y escribir
void modificar_permisos(){

    if(chmod("calificaciones.txt", 0600) == 0){
        printf("se modificaron los permisos correctamente\n");
    }else{
        printf("no se pudieron modificar los permisos\n");
    }
}

int main(){

    //funcion para crear el archivo
    crear_archivo();
    //funcion para crear la carpeta
    crear_carpeta();
    //funcion para crear el respaldo
    crear_respaldo();
    //funcion para consutlar el tamaño y permisos 
    consulta();
    //funcion para modificar los permisos
    modificar_permisos();
    //segunda funcion para consultar el tamaño y permisos despues de la modificacion
    consulta();
    //funcion para restaurar el archivo por posible perdida, solo se activa cuando se pierde el archivo.
    //restaurar();
    return 0;
}
