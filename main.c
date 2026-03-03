#include <stdio.h>
#include <stdlib.h>

int main() {
    // 1. Un cuadro de información simple
    system("zenity --info --title='Mi Programa en C' --text='¡Hola! Este es un cuadro de diálogo real.' --width=300");

    // 2. Un cuadro de pregunta (Si/No)
    int respuesta = system("zenity --question --title='Confirmación' --text='¿Te gusta programar en Manjaro?' --width=300");

    if (respuesta == 0) {
        // En Linux, 0 suele significar "OK" o "Éxito"
        system("zenity --info --text='¡Genial! A mí también me gusta.'");
    } else {
        system("zenity --error --text='Vaya... quizá otro día.'");
    }

    return 0;
}