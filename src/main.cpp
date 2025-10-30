/**
 * @file main.cpp
 * @brief Programa principal del carrito de sumo
 */

#include <Arduino.h>
#include "ControladorMotores.h"
#include "ControladorUltrasonico.h"
#include "ControladorInfrarrojo.h"

// Definir MODO_DEBUG para activar mensajes seriales
 #define MODO_DEBUG

// Constantes de configuracion
const uint8_t VELOCIDAD_NORMAL = 200;
const uint8_t VELOCIDAD_GIRO = 250;
const unsigned long TIEMPO_ESPERA = 100; // ms

// Instancias de controladores
ControladorMotores controlador_motores;
ControladorUltrasonico ultrasonico_izquierdo(PIN_ULTRASONIC_IZQ_TRIG, PIN_ULTRASONIC_IZQ_ECHO, "Izquierdo");
ControladorUltrasonico ultrasonico_derecho(PIN_ULTRASONIC_DER_TRIG, PIN_ULTRASONIC_DER_ECHO, "Derecho");
ControladorInfrarrojo infrarrojo_izquierdo(PIN_IR_IZQ, "Izquierdo");
ControladorInfrarrojo infrarrojo_central(PIN_IR_CEN, "Centro");
ControladorInfrarrojo infrarrojo_derecho(PIN_IR_DER, "Derecho");

void setup() {
    #ifdef MODO_DEBUG
    Serial.begin(9600);
    Serial.println("Iniciando sistema del carrito de sumo...");
    #endif

    // Inicializar controladores
    controlador_motores.inicializar();
    ultrasonico_izquierdo.inicializar();
    ultrasonico_derecho.inicializar();
    infrarrojo_izquierdo.inicializar();
    infrarrojo_derecho.inicializar();
    infrarrojo_central.inicializar();

    #ifdef MODO_DEBUG
    Serial.println("Sistema inicializado correctamente");
    #endif

    // Pequena pausa para estabilizacion
    delay(500);
    //no inicia hasta que le actives los dos sensores laterales
    while(infrarrojo_izquierdo.detectarObjeto() == false || infrarrojo_derecho.detectarObjeto() == false);
}

void loop() {
    // Leer sensores
    bool objeto_frente_izq = ultrasonico_izquierdo.detectarObjeto();
    bool objeto_frente_der = ultrasonico_derecho.detectarObjeto();
    bool objeto_frente = infrarrojo_central.detectarObjeto();
    bool objeto_lateral_izq = infrarrojo_izquierdo.detectarObjeto();
    bool objeto_lateral_der = infrarrojo_derecho.detectarObjeto();

    // Logica de comportamiento del carrito de sumo
    if (objeto_frente_izq || objeto_frente_der || objeto_frente) {
        // Objeto al frente - atacar
        #ifdef MODO_DEBUG
        Serial.println("Objeto detectado al frente - Avanzando!");
        #endif
        controlador_motores.avanzar(VELOCIDAD_NORMAL);
    }
    else if (objeto_lateral_izq) {
        // Objeto a la izquierda - girar derecha
        #ifdef MODO_DEBUG
        Serial.println("Objeto detectado a la izquierda - Girando derecha");
        #endif
        controlador_motores.girarIzquierda(VELOCIDAD_GIRO);
        //controlador_motores.retroceder(VELOCIDAD_NORMAL / 4);
    }
    else if (objeto_lateral_der) {
        // Objeto a la derecha - girar izquierda
        #ifdef MODO_DEBUG
        Serial.println("Objeto detectado a la derecha - Girando izquierda");
        #endif
        controlador_motores.girarDerecha(VELOCIDAD_GIRO);
        //controlador_motores.retroceder(VELOCIDAD_NORMAL / 4);
    }
    else {
        // Buscar oponente - patron de busqueda
        #ifdef MODO_DEBUG
        Serial.println("Buscando oponente...");
        #endif
        controlador_motores.avanzar(VELOCIDAD_NORMAL / 5);
        
    }

    delay(TIEMPO_ESPERA);
}