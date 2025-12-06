/*
 * ============================================================================
 * PLANKTON: EL ROBO DE LA FÓRMULA RECURSIVA
 * ============================================================================
 * 
 * proyecto final de graficación por computadora
 * mini-película de 2 minutos con estructuras de datos
 * 
 * compilación:
 * mac:     gcc plankton_final.c -o plankton -framework OpenGL -framework GLUT
 * linux:   gcc plankton_final.c -o plankton -lGL -lGLU -lglut -lm
 * windows: gcc plankton_final.c -o plankton.exe -lopengl32 -lglu32 -lfreeglut
 * 
 * controles:
 *   1-5     - cambiar animación
 *   espacio - pausar/reanudar
 *   r       - reiniciar
 *   m       - mostrar/ocultar menú
 *   flechas - mover plankton
 *   a/d     - mover karen izquierda/derecha
 *   esc     - salir
 * 
 * ============================================================================
 */

#ifdef __APPLE__
    #include <GLUT/glut.h>
#else
    #include <GL/glut.h>
#endif

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define PI 3.14159265358979323846

const int ANCHO_VENTANA = 1024;
const int ALTO_VENTANA = 768;

// dimensiones de la subventana del menú
const int MENU_ANCHO = 200;
const int MENU_ALTO = 300;
const int MENU_X = 10;
const int MENU_Y = 100;

// colores de plankton
const float PLANKTON_VERDE[]       = {0.18f, 0.55f, 0.18f};
const float PLANKTON_VERDE_OSCURO[]= {0.10f, 0.40f, 0.10f};
const float PLANKTON_VERDE_CLARO[] = {0.30f, 0.70f, 0.30f};
const float OJO_BLANCO[]           = {1.0f, 1.0f, 0.95f};
const float OJO_AMARILLO[]         = {0.95f, 0.85f, 0.20f};
const float OJO_ROJO[]             = {0.85f, 0.15f, 0.15f};
const float PUPILA_NEGRO[]         = {0.0f, 0.0f, 0.0f};
const float CONTORNO_NEGRO[]       = {0.05f, 0.05f, 0.05f};

// colores de karen
const float KAREN_MARCO[]          = {0.45f, 0.45f, 0.50f};
const float KAREN_MARCO_OSCURO[]   = {0.30f, 0.30f, 0.35f};
const float KAREN_PANTALLA[]       = {0.05f, 0.15f, 0.05f};
const float KAREN_LINEA[]          = {0.20f, 0.95f, 0.20f};
const float KAREN_LINEA_BRILLO[]   = {0.40f, 1.0f, 0.40f};
const float KAREN_RUEDA[]          = {0.25f, 0.25f, 0.28f};

// colores de escenarios
const float PASILLO_PARED[]        = {0.96f, 0.80f, 0.55f};
const float PASILLO_PISO[]         = {0.75f, 0.73f, 0.70f};
const float BALDOSA_CLARA[]        = {0.82f, 0.80f, 0.77f};
const float BALDOSA_OSCURA[]       = {0.68f, 0.66f, 0.63f};
const float LAB_PARED[]            = {0.95f, 0.90f, 0.80f};
const float LAB_PUERTA[]           = {0.40f, 0.75f, 0.45f};
const float DISPENSADOR_AZUL[]     = {0.55f, 0.75f, 0.90f};

// colores del fondo
const float COLOR_FONDO[]          = {0.25f, 0.35f, 0.45f};
const float COLOR_PISO[]           = {0.50f, 0.45f, 0.40f};

//GLuint es para identificadores de texturas en OpenGL
GLuint texturaPiso = 0;  // textura del piso
GLuint texturaParedLab = 0; // textura de la pared
GLuint texturaBanqueta = 0; //textura de la banqueta
GLuint texturaDispensador = 0; //textura del dispensador
GLuint texturaExamen = 0; //textura del examen
GLuint texturaPasto = 0; //textura del pasto
GLuint texturaArbol = 0; //textura del árbol binario xd

int mostrarArbolKaren = 0; //1=mostrar, 0=no mostrar

// posición de plankton
float planktonPosX = -150.0f;
float planktonPosY = -50.0f;
float planktonEscala = 1.0f;

// posición de karen
float karenPosX = 200.0f;
float karenPosY = 50.0f;
float karenEscala = 1.0f;
float karenRotacionRuedas = 0.0f;  // rotación de las llantas
float karenVelocidad = 0.0f;       // velocidad actual

// posiciones Y de plankton y karen en cada escena
float planktonPosYPasillo = -50.0f; 
float planktonPosYLab = -200.0f;
float karenPosYPasillo = 50.0f;
float karenPosYLab = -100.0f;
float planktonPosYOficina = -150.0f;
float karenPosYOficina = -50.0f;


//variables globales - articulaciones de plankton
 

float anguloAntenaIzq = 0.0f;
float anguloAntenaDer = 0.0f;

float anguloBrazoIzq = 45.0f;
float anguloCodoIzq = 0.0f;
float anguloBrazoDer = -45.0f;
float anguloCodoDer = 0.0f;

float anguloCaderaIzq = 0.0f;
float anguloRodillaIzq = 0.0f;
float anguloCaderaDer = 0.0f;
float anguloRodillaDer = 0.0f;

// expresiones del ojo
float pupilaPosX = 0.0f;
float pupilaPosY = 0.0f;
float anguloCeja = 0.0f;
float ojoEntrecerrado = 0.0f;
float bocaAbierta = 0.0f;

//variables globales - karen

float karenFaseOnda = 0.0f;
float karenAmplitudOnda = 0.0f;

//variables globales - estado de la animación
int animacionActual = 0;
int animacionPausada = 0;
float tiempoAnimacion = 0.0f;
int escenaActual = 1;  // 1=pasillo, 2=laboratorio, 3=oficina

//variables globales - ventanas
int ventanaPrincipal = 0;
int subventanaMenu = 0;
int mostrarMenu = 1;

// botones del menú
int botonSeleccionado = -1;

//estructuras de datos
struct EventoTimeLine{
    float tiempoInicio; //cuando inicia el evento
    float duracion;     //duración del evento
    int escena;        //escena a la que pertenece el evento
    int animacion; //animacion de plnakton
    char dialogo[200]; //texto a mostrar
    float planktonPosX, planktonPosY;//posición X y Y de plankton
    float karenPosX, karenPosY;    //posición X y Y de karen
    struct EventoTimeLine* siguiente; //puntero al siguiente evento
};

//variables globales - timeline
struct EventoTimeLine* eventoInicio = NULL;
struct EventoTimeLine* eventoActual = NULL;
float tiempoTimeLine = 0.0f;
int modoAutomatico = 0; //1=automático, 0=manual
int timelineTerminado = 0; //1=terminado, 0=en progreso
float duracionTotal = 120.0f; //duración total del timeline

char dialogoActual[150] = "";
float tiempoDialogo = 0.0f;
float duracionDialogo = 15.0f; //15 segs pa que amarre


//funciones de dibujo básicas

// dibuja un círculo relleno
void dibujarCirculo(float cx, float cy, float radio, int segmentos) {
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx, cy);
        for (int i = 0; i <= segmentos; i++) {
            float angulo = 2.0f * PI * i / segmentos;
            float x = cx + radio * cos(angulo);
            float y = cy + radio * sin(angulo);
            glVertex2f(x, y);
        }
    glEnd();
}

// dibuja el contorno de un círculo
void dibujarCirculoContorno(float cx, float cy, float radio, int segmentos, float grosor) {
    glLineWidth(grosor);
    glBegin(GL_LINE_LOOP);
        for (int i = 0; i < segmentos; i++) {
            float angulo = 2.0f * PI * i / segmentos;
            float x = cx + radio * cos(angulo);
            float y = cy + radio * sin(angulo);
            glVertex2f(x, y);
        }
    glEnd();
}

// dibuja una elipse rellena
void dibujarElipse(float cx, float cy, float rx, float ry, int segmentos) {
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx, cy);
        for (int i = 0; i <= segmentos; i++) {
            float angulo = 2.0f * PI * i / segmentos;
            float x = cx + rx * cos(angulo);
            float y = cy + ry * sin(angulo);
            glVertex2f(x, y);
        }
    glEnd();
}

// dibuja el contorno de una elipse
void dibujarElipseContorno(float cx, float cy, float rx, float ry, int segmentos, float grosor) {
    glLineWidth(grosor);
    glBegin(GL_LINE_LOOP);
        for (int i = 0; i < segmentos; i++) {
            float angulo = 2.0f * PI * i / segmentos;
            float x = cx + rx * cos(angulo);
            float y = cy + ry * sin(angulo);
            glVertex2f(x, y);
        }
    glEnd();
}

// dibuja una línea gruesa
void dibujarLineaGruesa(float x1, float y1, float x2, float y2, float grosor) {
    glLineWidth(grosor);
    glBegin(GL_LINES);
        glVertex2f(x1, y1);
        glVertex2f(x2, y2);
    glEnd();
}

// dibuja un rectángulo relleno
void dibujarRectangulo(float x, float y, float ancho, float alto) {
    glBegin(GL_QUADS);
        glVertex2f(x, y);
        glVertex2f(x + ancho, y);
        glVertex2f(x + ancho, y + alto);
        glVertex2f(x, y + alto);
    glEnd();
}

// dibuja el contorno de un rectángulo
void dibujarRectanguloContorno(float x, float y, float ancho, float alto, float grosor) {
    glLineWidth(grosor);
    glBegin(GL_LINE_LOOP);
        glVertex2f(x, y);
        glVertex2f(x + ancho, y);
        glVertex2f(x + ancho, y + alto);
        glVertex2f(x, y + alto);
    glEnd();
}

// dibuja un rectángulo con esquinas redondeadas
void dibujarRectanguloRedondeado(float x, float y, float ancho, float alto, float radio, int segmentos) {
    float esquinas[4][2] = {
        {x + radio, y + radio},
        {x + ancho - radio, y + radio},
        {x + ancho - radio, y + alto - radio},
        {x + radio, y + alto - radio}
    };
    
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x + ancho/2, y + alto/2);
        
        for (int esquina = 0; esquina < 4; esquina++) {
            float anguloInicio = PI + esquina * PI/2;
            float anguloFin = anguloInicio + PI/2;
            
            for (int i = 0; i <= segmentos/4; i++) {
                float angulo = anguloInicio + (anguloFin - anguloInicio) * i / (segmentos/4);
                float px = esquinas[esquina][0] + radio * cos(angulo);
                float py = esquinas[esquina][1] + radio * sin(angulo);
                glVertex2f(px, py);
            }
        }
        glVertex2f(esquinas[0][0] + radio * cos(PI), esquinas[0][1] + radio * sin(PI));
    glEnd();
}

// dibuja texto en pantalla
void dibujarTexto(float x, float y, const char* texto, void* fuente) {
    glRasterPos2f(x, y);
    for (const char* c = texto; *c; c++) {
        glutBitmapCharacter(fuente, *c);
    }
}

// dibuja texto centrado
void dibujarTextoCentrado(float x, float y, const char* texto, void* fuente) {
    int ancho = 0;
    for (const char* c = texto; *c; c++) {
        ancho += glutBitmapWidth(fuente, *c);
    }
    dibujarTexto(x - ancho/2, y, texto, fuente);
}

GLuint cargarTextura(const char *ruta){
    int ancho, alto , canales;
    GLuint idTextura = 0;  // identificador de la textura

    //cargar imagen usando stb_image
    unsigned char* datos = stbi_load(ruta, &ancho, &alto, &canales, 3);
    // el numero 3 significa que queremos 3 canales (RGB)
    if (datos == NULL) {
        printf("Error al cargar la textura del piso: %s\n", stbi_failure_reason());
        return 0;
    }
    printf("Textura cargada: %s (%dx%d, %d canales)\n", ruta, ancho, alto, canales);

    //generar textura OpenGL
    glGenTextures(1, &idTextura);
    glBindTexture(GL_TEXTURE_2D, idTextura);

    //configuracion de parámetros de la textura
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    //cargar los datos en opengl
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, ancho, alto, 0, GL_RGB, GL_UNSIGNED_BYTE, datos);
    //liberar memoria de la imagen cargada
    stbi_image_free(datos);

    return idTextura;

}

//funciones para manejar el timeline
struct EventoTimeLine* crearEvento(float tiempo, float duracion, int escena, int anim,
                                 const char* dialogo, float pX, float pY, float kX, float kY) {
    struct EventoTimeLine* nuevoEvento = (struct EventoTimeLine*)malloc(sizeof(struct EventoTimeLine));
    if(nuevoEvento == NULL){
        printf("Error al asignar memoria para nuevo evento \n");
        return NULL;
    }
    //inicializar los datos
    nuevoEvento->tiempoInicio = tiempo;
    nuevoEvento->duracion = duracion;
    nuevoEvento->escena = escena;
    nuevoEvento->animacion = anim;
    strncpy(nuevoEvento->dialogo, dialogo, sizeof(nuevoEvento->dialogo)-1);
    nuevoEvento->dialogo[sizeof(nuevoEvento->dialogo)-1] = '\0'; //asegurar terminación
    nuevoEvento->planktonPosX = pX;
    nuevoEvento->planktonPosY = pY;
    nuevoEvento->karenPosX = kX;
    nuevoEvento->karenPosY = kY;
    nuevoEvento->siguiente = NULL;
    return nuevoEvento;
}

void agregarEvento(struct EventoTimeLine** inicio, struct EventoTimeLine* nuevoEvento) {
    //caso base : si la lista está vacía, el nuevo evento es el primero
    if (*inicio == NULL) {
        *inicio = nuevoEvento;
        printf("Evento agregado: t=%.2fs, esc=%d, anim=%d\n", nuevoEvento->tiempoInicio,
               nuevoEvento->escena, nuevoEvento->animacion);
        return;
    }

    //caso recursivo: avanzar hasta el final de la lista
    if((*inicio)->siguiente == NULL){
        (*inicio)->siguiente = nuevoEvento;
        printf("Evento agregado: t=%.2fs, esc=%d, anim=%d\n", nuevoEvento->tiempoInicio,
               nuevoEvento->escena, nuevoEvento->animacion);
    } else {
        agregarEvento(&((*inicio)->siguiente), nuevoEvento);
    }
}

//func recursiva pa buscar el evento actual segun el tiempo
struct EventoTimeLine* buscarEventoActual(struct EventoTimeLine* evento, float tiempo){
    //caso base
    if(evento == NULL){
        return NULL;
    }
    //caso base 2
    float tiempoFin = evento->tiempoInicio + evento->duracion;

    if(tiempo >= evento->tiempoInicio && tiempo < tiempoFin){
        return evento;
    }
    //caso recursivo: busca el sig nodo
    return buscarEventoActual(evento->siguiente, tiempo);
}
//pa liberar memoria
void liberarTimeline(struct EventoTimeLine* evento){
    if(evento == NULL){
        return;
    }
    liberarTimeline(evento->siguiente);
    free(evento);
}

/* ============================================================================
 * dibujar plankton
 * ============================================================================ */

void dibujarPlankton() {
    glPushMatrix();
    glTranslatef(planktonPosX, planktonPosY, 0.0f);
    glScalef(planktonEscala, planktonEscala, 1.0f);
    
    // ========== piernas ==========
    glPushMatrix();
        // pierna izquierda
        glPushMatrix();
            glTranslatef(-15.0f, -45.0f, 0.0f);
            glRotatef(anguloCaderaIzq, 0.0f, 0.0f, 1.0f);
            
            // muslo
            glColor3fv(CONTORNO_NEGRO);
            dibujarLineaGruesa(0, 0, 0, -35, 8.0f);
            glColor3fv(PLANKTON_VERDE);
            dibujarLineaGruesa(0, 0, 0, -35, 5.0f);
            
            // rodilla y pantorrilla
            glTranslatef(0.0f, -35.0f, 0.0f);
            glRotatef(anguloRodillaIzq, 0.0f, 0.0f, 1.0f);
            
            glColor3fv(CONTORNO_NEGRO);
            dibujarLineaGruesa(0, 0, 0, -30, 7.0f);
            glColor3fv(PLANKTON_VERDE);
            dibujarLineaGruesa(0, 0, 0, -30, 4.0f);
            
            // pie
            glColor3fv(CONTORNO_NEGRO);
            dibujarElipse(0, -35, 12, 6, 20);
            glColor3fv(PLANKTON_VERDE_OSCURO);
            dibujarElipse(0, -35, 10, 5, 20);
        glPopMatrix();
        
        // pierna derecha
        glPushMatrix();
            glTranslatef(15.0f, -45.0f, 0.0f);
            glRotatef(anguloCaderaDer, 0.0f, 0.0f, 1.0f);
            
            glColor3fv(CONTORNO_NEGRO);
            dibujarLineaGruesa(0, 0, 0, -35, 8.0f);
            glColor3fv(PLANKTON_VERDE);
            dibujarLineaGruesa(0, 0, 0, -35, 5.0f);
            
            glTranslatef(0.0f, -35.0f, 0.0f);
            glRotatef(anguloRodillaDer, 0.0f, 0.0f, 1.0f);
            
            glColor3fv(CONTORNO_NEGRO);
            dibujarLineaGruesa(0, 0, 0, -30, 7.0f);
            glColor3fv(PLANKTON_VERDE);
            dibujarLineaGruesa(0, 0, 0, -30, 4.0f);
            
            glColor3fv(CONTORNO_NEGRO);
            dibujarElipse(0, -35, 12, 6, 20);
            glColor3fv(PLANKTON_VERDE_OSCURO);
            dibujarElipse(0, -35, 10, 5, 20);
        glPopMatrix();
    glPopMatrix();
    
    // ========== cuerpo principal ==========
    glColor3fv(CONTORNO_NEGRO);
    dibujarElipse(0, 0, 48, 70, 40);
    glColor3fv(PLANKTON_VERDE);
    dibujarElipse(0, 0, 45, 67, 40);
    
    // brillo del cuerpo
    glColor3fv(PLANKTON_VERDE_CLARO);
    dibujarElipse(-15, 20, 12, 25, 20);
    
    // ========== brazos ==========
    // brazo izquierdo
    glPushMatrix();
        glTranslatef(-40.0f, 10.0f, 0.0f);
        glRotatef(anguloBrazoIzq, 0.0f, 0.0f, 1.0f);
        
        glColor3fv(CONTORNO_NEGRO);
        dibujarLineaGruesa(0, 0, -35, 0, 8.0f);
        glColor3fv(PLANKTON_VERDE);
        dibujarLineaGruesa(0, 0, -35, 0, 5.0f);
        
        glTranslatef(-35.0f, 0.0f, 0.0f);
        glRotatef(anguloCodoIzq, 0.0f, 0.0f, 1.0f);
        
        glColor3fv(CONTORNO_NEGRO);
        dibujarLineaGruesa(0, 0, -25, -10, 7.0f);
        glColor3fv(PLANKTON_VERDE);
        dibujarLineaGruesa(0, 0, -25, -10, 4.0f);
        
        // mano
        glColor3fv(CONTORNO_NEGRO);
        dibujarCirculo(-28, -12, 10, 16);
        glColor3fv(PLANKTON_VERDE);
        dibujarCirculo(-28, -12, 8, 16);
    glPopMatrix();
    
    // brazo derecho
    glPushMatrix();
        glTranslatef(40.0f, 10.0f, 0.0f);
        glRotatef(anguloBrazoDer, 0.0f, 0.0f, 1.0f);
        
        glColor3fv(CONTORNO_NEGRO);
        dibujarLineaGruesa(0, 0, 35, 0, 8.0f);
        glColor3fv(PLANKTON_VERDE);
        dibujarLineaGruesa(0, 0, 35, 0, 5.0f);
        
        glTranslatef(35.0f, 0.0f, 0.0f);
        glRotatef(anguloCodoDer, 0.0f, 0.0f, 1.0f);
        
        glColor3fv(CONTORNO_NEGRO);
        dibujarLineaGruesa(0, 0, 25, -10, 7.0f);
        glColor3fv(PLANKTON_VERDE);
        dibujarLineaGruesa(0, 0, 25, -10, 4.0f);
        
        glColor3fv(CONTORNO_NEGRO);
        dibujarCirculo(28, -12, 10, 16);
        glColor3fv(PLANKTON_VERDE);
        dibujarCirculo(28, -12, 8, 16);
    glPopMatrix();
    
    // ========== antenas ==========
    // antena izquierda
    glPushMatrix();
        glTranslatef(-8.0f, 65.0f, 0.0f);
        glRotatef(-15.0f + anguloAntenaIzq, 0.0f, 0.0f, 1.0f);
        
        glColor3fv(CONTORNO_NEGRO);
        dibujarLineaGruesa(0, 0, -15, 45, 5.0f);
        glColor3fv(PLANKTON_VERDE);
        dibujarLineaGruesa(0, 0, -15, 45, 3.0f);
        
        glColor3fv(CONTORNO_NEGRO);
        dibujarCirculo(-15, 48, 8, 16);
        glColor3fv(PLANKTON_VERDE);
        dibujarCirculo(-15, 48, 6, 16);
    glPopMatrix();
    
    // antena derecha
    glPushMatrix();
        glTranslatef(8.0f, 65.0f, 0.0f);
        glRotatef(15.0f + anguloAntenaDer, 0.0f, 0.0f, 1.0f);
        
        glColor3fv(CONTORNO_NEGRO);
        dibujarLineaGruesa(0, 0, 15, 45, 5.0f);
        glColor3fv(PLANKTON_VERDE);
        dibujarLineaGruesa(0, 0, 15, 45, 3.0f);
        
        glColor3fv(CONTORNO_NEGRO);
        dibujarCirculo(15, 48, 8, 16);
        glColor3fv(PLANKTON_VERDE);
        dibujarCirculo(15, 48, 6, 16);
    glPopMatrix();
    
    // ========== ojo único ==========
    glPushMatrix();
        glTranslatef(0.0f, 20.0f, 0.0f);
        
        glColor3fv(CONTORNO_NEGRO);
        dibujarElipse(0, 0, 38, 32, 32);
        
        glColor3fv(OJO_AMARILLO);
        dibujarElipse(0, 0, 35, 29, 32);
        
        glColor3fv(OJO_BLANCO);
        dibujarElipse(-8, 8, 10, 8, 16);
        
        // iris
        float irisX = pupilaPosX * 10.0f;
        float irisY = pupilaPosY * 8.0f;
        
        glColor3fv(CONTORNO_NEGRO);
        dibujarCirculo(irisX, irisY, 18, 24);
        glColor3fv(OJO_ROJO);
        dibujarCirculo(irisX, irisY, 16, 24);
        
        // pupila
        glColor3fv(PUPILA_NEGRO);
        dibujarCirculo(irisX + pupilaPosX * 3, irisY + pupilaPosY * 2, 8, 20);
        
        // brillo
        glColor3f(1.0f, 1.0f, 1.0f);
        dibujarCirculo(irisX + 4, irisY + 4, 3, 12);
        
        // párpado
        if (ojoEntrecerrado > 0.01f) {
            glColor3fv(PLANKTON_VERDE);
            float parpadoY = 29 - ojoEntrecerrado * 35;
            dibujarRectangulo(-40, parpadoY, 80, 40);
            glColor3fv(CONTORNO_NEGRO);
            glLineWidth(3.0f);
            glBegin(GL_LINES);
                glVertex2f(-35, parpadoY);
                glVertex2f(35, parpadoY);
            glEnd();
        }
        
        // ceja
        glPushMatrix();
            glTranslatef(0.0f, 35.0f, 0.0f);
            glRotatef(anguloCeja, 0.0f, 0.0f, 1.0f);
            
            glColor3fv(CONTORNO_NEGRO);
            glLineWidth(8.0f);
            glBegin(GL_LINES);
                glVertex2f(-25.0f, 0.0f);
                glVertex2f(25.0f, 0.0f);
            glEnd();
            
            glColor3fv(PLANKTON_VERDE_OSCURO);
            glLineWidth(5.0f);
            glBegin(GL_LINES);
                glVertex2f(-24.0f, 0.0f);
                glVertex2f(24.0f, 0.0f);
            glEnd();
        glPopMatrix();
    glPopMatrix();
    
    // ========== bigote ==========
    /*glPushMatrix();
        glTranslatef(0.0f, -5.0f, 0.0f);
        
        glColor3fv(CONTORNO_NEGRO);
        glLineWidth(6.0f);
        glBegin(GL_LINE_STRIP);
            glVertex2f(-35.0f, 0.0f);
            glVertex2f(-22.0f, 2.0f);
            glVertex2f(-10.0f, 3.0f);
            glVertex2f(0.0f, 2.0f);
        glEnd();
        glBegin(GL_LINE_STRIP);
            glVertex2f(0.0f, 2.0f);
            glVertex2f(10.0f, 3.0f);
            glVertex2f(22.0f, 2.0f);
            glVertex2f(35.0f, 0.0f);
        glEnd();
        
        // rizos
        glColor3fv(PLANKTON_VERDE_OSCURO);
        dibujarCirculo(-37.0f, -2.0f, 4, 12);
        glColor3fv(CONTORNO_NEGRO);
        dibujarCirculoContorno(-37.0f, -2.0f, 4, 12, 2.0f);
        
        glColor3fv(PLANKTON_VERDE_OSCURO);
        dibujarCirculo(37.0f, -2.0f, 4, 12);
        glColor3fv(CONTORNO_NEGRO);
        dibujarCirculoContorno(37.0f, -2.0f, 4, 12, 2.0f);
    glPopMatrix();*/
    
    // ========== boca ==========
    if (bocaAbierta > 0.01f) {
        glColor3fv(CONTORNO_NEGRO);
        float alturaBoca = bocaAbierta * 15.0f;
        dibujarElipse(0, -35, 15, alturaBoca, 20);
        
        glColor3f(0.4f, 0.1f, 0.1f);
        dibujarElipse(0, -35, 12, alturaBoca - 2, 20);
    }
    
    glPopMatrix();
}

/* ============================================================================
 * dibujar karen con llantas
 * ============================================================================ */

void dibujarKaren() {
    glPushMatrix();
        glTranslatef(karenPosX, karenPosY, 0.0f);
        glScalef(karenEscala, karenEscala, 1.0f);
        
        // ========== llantas (ruedas) ==========
        // llanta izquierda
        glPushMatrix();
            glTranslatef(-55.0f, -190.0f, 0.0f);
            glRotatef(karenRotacionRuedas, 0.0f, 0.0f, 1.0f);
            
            // rueda exterior
            glColor3fv(CONTORNO_NEGRO);
            dibujarCirculo(0, 0, 22, 24);
            glColor3fv(KAREN_RUEDA);
            dibujarCirculo(0, 0, 20, 24);
            
            // rin
            glColor3f(0.6f, 0.6f, 0.65f);
            dibujarCirculo(0, 0, 12, 20);
            
            // rayos del rin
            glColor3fv(KAREN_RUEDA);
            glLineWidth(3.0f);
            for (int i = 0; i < 6; i++) {
                float angulo = i * PI / 3;
                glBegin(GL_LINES);
                    glVertex2f(0, 0);
                    glVertex2f(cos(angulo) * 10, sin(angulo) * 10);
                glEnd();
            }
            
            // centro
            glColor3f(0.4f, 0.4f, 0.45f);
            dibujarCirculo(0, 0, 5, 12);
        glPopMatrix();
        
        // llanta derecha
        glPushMatrix();
            glTranslatef(55.0f, -190.0f, 0.0f);
            glRotatef(karenRotacionRuedas, 0.0f, 0.0f, 1.0f);
            
            glColor3fv(CONTORNO_NEGRO);
            dibujarCirculo(0, 0, 22, 24);
            glColor3fv(KAREN_RUEDA);
            dibujarCirculo(0, 0, 20, 24);
            
            glColor3f(0.6f, 0.6f, 0.65f);
            dibujarCirculo(0, 0, 12, 20);
            
            glColor3fv(KAREN_RUEDA);
            glLineWidth(3.0f);
            for (int i = 0; i < 6; i++) {
                float angulo = i * PI / 3;
                glBegin(GL_LINES);
                    glVertex2f(0, 0);
                    glVertex2f(cos(angulo) * 10, sin(angulo) * 10);
                glEnd();
            }
            
            glColor3f(0.4f, 0.4f, 0.45f);
            dibujarCirculo(0, 0, 5, 12);
        glPopMatrix();
        
        // ========== base con soporte para llantas ==========
        // plataforma
        glColor3fv(KAREN_MARCO_OSCURO);
        dibujarRectangulo(-60, -175, 120, 15);
        glColor3fv(CONTORNO_NEGRO);
        dibujarRectanguloContorno(-60, -175, 120, 15, 2.0f);
        
        // ========== poste ==========
        glColor3fv(CONTORNO_NEGRO);
        dibujarRectangulo(-12, -160, 24, 110);
        glColor3fv(KAREN_MARCO_OSCURO);
        dibujarRectangulo(-10, -158, 20, 106);
        
        // ========== pantalla/monitor ==========
        glColor3fv(CONTORNO_NEGRO);
        dibujarRectanguloRedondeado(-95, -55, 190, 140, 10, 32);
        glColor3fv(KAREN_MARCO);
        dibujarRectanguloRedondeado(-92, -52, 184, 134, 8, 32);
        
        glColor3fv(KAREN_MARCO_OSCURO);
        dibujarRectanguloRedondeado(-85, -45, 170, 120, 5, 32);
        
        glColor3fv(KAREN_PANTALLA);
        dibujarRectangulo(-80, -40, 160, 110);

        //efecto de iluminacion en la pantalla
        if (karenAmplitudOnda>0.01 || mostrarArbolKaren){
            //resplandor verde que ilumina alrededor de la pantalla
            glEnable(GL_BLEND); 
            glBlendFunc(GL_SRC_ALPHA, GL_ONE); //modo aditivo para simular luz

            for (int i = 4; i > 0; i--) {
                float escala = 1.0f + (i * 0.03f);  // Crece hacia afuera
                float alpha = 0.08f / i;             // Más transparente hacia afuera
                
                glColor4f(0.2f, 1.0f, 0.2f, alpha);
                glPushMatrix();
                    glTranslatef(0, 15, 0);  // Centro de la pantalla
                    glScalef(escala, escala, 1.0f);
                    dibujarRectangulo(-80, -40, 160, 110);
                glPopMatrix();
            }
            
            // Restaurar blending normal
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            glDisable(GL_BLEND);

        }


        if (mostrarArbolKaren && texturaArbol != 0) {
            // mostrar imagen del árbol binario en la pantalla
            glEnable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, texturaArbol);
            glColor3f(1.0f, 1.0f, 1.0f);  // color blanco para no alterar la textura
            
            glBegin(GL_QUADS);
                glTexCoord2f(0.0f, 1.0f); glVertex2f(-75, -35);   // esquina inferior izq
                glTexCoord2f(1.0f, 1.0f); glVertex2f(75, -35);    // esquina inferior der
                glTexCoord2f(1.0f, 0.0f); glVertex2f(75, 65);     // esquina superior der
                glTexCoord2f(0.0f, 0.0f); glVertex2f(-75, 65);    // esquina superior izq
            glEnd();
            
            glDisable(GL_TEXTURE_2D);
        }else if (karenAmplitudOnda > 0.01f) {
            glLineWidth(3.0f);
            glColor3fv(KAREN_LINEA);
            glBegin(GL_LINE_STRIP);
                for (int i = 0; i < 40; i++) {
                    float x = -70 + i * 3.5f;
                    float y = 25 + sin(karenFaseOnda + i * 0.4f) * karenAmplitudOnda * 25.0f;
                    glVertex2f(x, y);
                }
            glEnd();
            
            // brillo de la línea
            glLineWidth(6.0f);
            glColor4f(KAREN_LINEA_BRILLO[0], KAREN_LINEA_BRILLO[1], KAREN_LINEA_BRILLO[2], 0.3f);
            glBegin(GL_LINE_STRIP);
                for (int i = 0; i < 40; i++) {
                    float x = -70 + i * 3.5f;
                    float y = 25 + sin(karenFaseOnda + i * 0.4f) * karenAmplitudOnda * 25.0f;
                    glVertex2f(x, y);
                }
            glEnd();
        } else {
            glColor3fv(KAREN_LINEA);
            glLineWidth(2.0f);
            glBegin(GL_LINES);
                glVertex2f(-70, 25);
                glVertex2f(70, 25);
            glEnd();
        }
        
        // ========== ojos de karen ==========
        /*glColor3fv(KAREN_LINEA);
        glLineWidth(4.0f);
        
        glBegin(GL_LINES);
            glVertex2f(-45, 55);
            glVertex2f(-20, 55);
        glEnd();
        
        glBegin(GL_LINES);
            glVertex2f(20, 55);
            glVertex2f(45, 55);
        glEnd();*/
        
        // brillo de pantalla
        glColor4f(1.0f, 1.0f, 1.0f, 0.1f);
        glBegin(GL_QUADS);
            glVertex2f(-75, 60);
            glVertex2f(-30, 60);
            glVertex2f(-40, 30);
            glVertex2f(-75, 30);
        glEnd();
    
    glPopMatrix();
}

/* ============================================================================
 * escenarios
 * ============================================================================ */

// escena 1: pasillo de la facultad con textura de baldosas
void dibujarEscenaPasillo() {
    // fondo punto de fuga
    glColor3f(0.7f, 0.7f, 0.75f); 
    dibujarRectangulo(-640, -360, 1280, 720);

    // pared del fondo
    glColor3fv(PASILLO_PARED);
    dibujarRectangulo(-100, -50, 200, 200);
    glColor3fv(CONTORNO_NEGRO);
    dibujarRectanguloContorno(-100, -50, 200, 200, 3.0f);

    // ========== pared izquierda con postes y ventanas ==========
    glColor3f(1.0f, 1.0f, 0.95f);
    glBegin(GL_QUADS);
        glVertex2f(-640, -360);
        glVertex2f(-100, -50);
        glVertex2f(-100, 150);
        glVertex2f(-640, 360);
    glEnd();

    // ========== pared derecha con postes y ventanas ==========
    glColor3f(1.0f, 1.0f, 0.95f);
    glBegin(GL_QUADS);
        glVertex2f(640, -360);
        glVertex2f(100, -50);
        glVertex2f(100, 150);
        glVertex2f(640, 360);
    glEnd();

    glColor3fv(CONTORNO_NEGRO);
    glLineWidth(3.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2f(-640, -360);
        glVertex2f(-100, -50);
        glVertex2f(-100, 150);
        glVertex2f(-640, 360);
    glEnd();

    //pasto der
    if (texturaPasto != 0) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texturaPasto);
        glColor3f(1.0f, 1.0f, 1.0f);
        
        //glColor3f(1.0f, 1.0f, 0.95f);
        glBegin(GL_TRIANGLES);
            glTexCoord2f(0.0f, 0.0f);
            glVertex2f(640, -360);
            glTexCoord2f(5.0f, 0.0f);
            glVertex2f(100, -50);
            glTexCoord2f(5.0f, 1.0f);
            glVertex2f(640, -50);
        glEnd();
        glDisable(GL_TEXTURE_2D);
    }

    glColor3fv(CONTORNO_NEGRO);
    dibujarLineaGruesa(100.0f,-50.0f,640.0f,-50.0f,2.0f);

    //pasto izq
    if (texturaPasto != 0) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texturaPasto);
        glColor3f(1.0f, 1.0f, 1.0f);
        
        glBegin(GL_TRIANGLES);
            glTexCoord2f(0.0f, 0.0f);
            glVertex2f(-640, -360);
            glTexCoord2f(5.0f, 0.0f);
            glVertex2f(-100, -50);
            glTexCoord2f(5.0f, 1.0f);
            glVertex2f(-640, -50);
        glEnd();
        glDisable(GL_TEXTURE_2D);
    }
    glColor3fv(CONTORNO_NEGRO);
    dibujarLineaGruesa(100.0f,-50.0f,640.0f,-50.0f,2.0f);

    // postes izquierdos
    for (int i = 0; i <= 4; i++) {
        float t = i * 0.25f;
        float xPos = -640 + (-100 - (-640)) * t;
        float yPiso = -360 + (-50 - (-360)) * t;
        float yTecho = 360 + (150 - 360) * t;
        float anchoPoste = 25.0f * (1.0f - t * 0.5f);
        
        glColor3fv(PASILLO_PARED);
        glBegin(GL_QUADS);
            glVertex2f(xPos - anchoPoste/2, yPiso);
            glVertex2f(xPos + anchoPoste/2, yPiso);
            glVertex2f(xPos + anchoPoste/2, yTecho);
            glVertex2f(xPos - anchoPoste/2, yTecho);
        glEnd();
        
        glColor3fv(CONTORNO_NEGRO);
        glLineWidth(2.0f);
        glBegin(GL_LINE_LOOP);
            glVertex2f(xPos - anchoPoste/2, yPiso);
            glVertex2f(xPos + anchoPoste/2, yPiso);
            glVertex2f(xPos + anchoPoste/2, yTecho);
            glVertex2f(xPos - anchoPoste/2, yTecho);
        glEnd();
    }
    
    
    // postes derechos
    for (int i = 0; i <= 4; i++) {
        float t = i * 0.25f;
        float xPos = 640 + (100 - 640) * t;
        float yPiso = -360 + (-50 - (-360)) * t;
        float yTecho = 360 + (150 - 360) * t;
        float anchoPoste = 25.0f * (1.0f - t * 0.5f);
        
        glColor3fv(PASILLO_PARED);
        glBegin(GL_QUADS);
            glVertex2f(xPos - anchoPoste/2, yPiso);
            glVertex2f(xPos + anchoPoste/2, yPiso);
            glVertex2f(xPos + anchoPoste/2, yTecho);
            glVertex2f(xPos - anchoPoste/2, yTecho);
        glEnd();
        
        glColor3fv(CONTORNO_NEGRO);
        glLineWidth(2.0f);
        glBegin(GL_LINE_LOOP);
            glVertex2f(xPos - anchoPoste/2, yPiso);
            glVertex2f(xPos + anchoPoste/2, yPiso);
            glVertex2f(xPos + anchoPoste/2, yTecho);
            glVertex2f(xPos - anchoPoste/2, yTecho);
        glEnd();
    }
    
    glColor3fv(CONTORNO_NEGRO);
    glLineWidth(3.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2f(640, -360);
        glVertex2f(100, -50);
        glVertex2f(100, 150);
        glVertex2f(640, 360);
    glEnd();

    // ========== techo ==========
    glColor3f(0.85f, 0.82f, 0.78f);
    glBegin(GL_QUADS);
        glVertex2f(-640, 360);
        glVertex2f(-100, 150);
        glVertex2f(100, 150);
        glVertex2f(640, 360);
    glEnd();
    glColor3fv(CONTORNO_NEGRO);
    glLineWidth(3.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2f(-640, 360);
        glVertex2f(-100, 150);
        glVertex2f(100, 150);
        glVertex2f(640, 360);
    glEnd();

    // ========== piso con textura de baldosas ==========
    if (texturaPiso != 0) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texturaPiso);
        glColor3f(1.0f, 1.0f, 1.0f);
        
        // Dividir en tiras horizontales para evitar distorsión
        int numTiras = 15;  // Más tiras = menos distorsión
        for (int i = 0; i < numTiras; i++) {
            float t1 = (float)i / numTiras;
            float t2 = (float)(i + 1) / numTiras;
            
            // Interpolación lineal de perspectiva
            float x1_izq = -640 + (-100 - (-640)) * t1;
            float x2_izq = -640 + (-100 - (-640)) * t2;
            float x1_der = 640 + (100 - 640) * t1;
            float x2_der = 640 + (100 - 640) * t2;
            
            float y1 = -360 + (-50 - (-360)) * t1;
            float y2 = -360 + (-50 - (-360)) * t2;
            
            // Coordenadas de textura
            float texY1 = t1 * 4.0f;
            float texY2 = t2 * 4.0f;
            
            glBegin(GL_QUADS);
                glTexCoord2f(0.0f, texY1);
                glVertex2f(x1_izq, y1);
                
                glTexCoord2f(1.0f, texY1);
                glVertex2f(x1_der, y1);
                
                glTexCoord2f(1.0f, texY2);
                glVertex2f(x2_der, y2);
                
                glTexCoord2f(0.0f, texY2);
                glVertex2f(x2_izq, y2);
            glEnd();
        }
        
        glDisable(GL_TEXTURE_2D);
    }
    
    // contorno del piso
    glColor3fv(CONTORNO_NEGRO);
    glLineWidth(3.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2f(-640, -360);
        glVertex2f(-100, -50);
        glVertex2f(100, -50);
        glVertex2f(640, -360);
    glEnd();
}

// escena 2: laboratorio de robótica
void dibujarEscenaLaboratorio() {

    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
            glTexCoord2f(0.0f, 0.0f);
            glVertex2f(-640, -360);     // ← Esquina inferior izquierda
            glTexCoord2f(6.0f, 0.0f);   // ← 6 repeticiones horizontales
            glVertex2f(640, -360);      // ← Esquina inferior derecha
            glTexCoord2f(6.0f, 3.0f);   // ← 3 repeticiones verticales
            glVertex2f(640, 360);       // ← Esquina superior derecha
            glTexCoord2f(0.0f, 3.0f);
            glVertex2f(-640, 360);      // ← Esquina superior izquierda
        glEnd();

    //PARED PRINCIPAL CON TEXTURA 
    if (texturaParedLab != 0) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texturaParedLab);
        glColor3f(1.0f, 1.0f, 1.0f); //color blanco
        
        // Pared trasera completa con textura
        glBegin(GL_QUADS);
            glTexCoord2f(0.0f, 0.0f);
            glVertex2f(-640, -200);     // ← Esquina inferior izquierda
            glTexCoord2f(2.0f, 0.0f);   // ← 6 repeticiones horizontales
            glVertex2f(220, -200);      // ← Esquina inferior derecha
            glTexCoord2f(2.0f, 1.0f);   // ← 3 repeticiones verticales
            glVertex2f(220, 200);       // ← Esquina superior derecha
            glTexCoord2f(0.0f, 1.0f);
            glVertex2f(-640, 200);      // ← Esquina superior izquierda
        glEnd();

        glColor3fv(CONTORNO_NEGRO);
        dibujarRectanguloContorno(-640, -200, 860, 400, 3.0f);
        
        glDisable(GL_TEXTURE_2D);
    } else {
        // Fallback si no hay textura
        glColor3f(0.92f, 0.88f, 0.78f);
        dibujarRectangulo(-640, -360, 1280, 720);
    }

    glColor3fv(CONTORNO_NEGRO);
    glBegin(GL_LINES);
        glVertex2f(240, 200); 
        glVertex2f(240, -200);
    glEnd();

    //ventanas
    glColor3fv(CONTORNO_NEGRO);
    dibujarRectangulo(-600.0f,110.0f,140.0f,70.0f);
    dibujarRectangulo(-410.0f,110.0f,140.0f,70.0f);
    dibujarRectangulo(-220.0f,110.0f,140.0f,70.0f);
    dibujarRectangulo(-30.0f,110.0f,140.0f,70.0f);
    


    // ========== VIGA SUPERIOR (encima de la textura) ==========
    //color beige
    glColor3f(0.96f, 0.96f, 0.86f); 
    //glColor3f(0.35f, 0.30f, 0.28f); //color marrón oscuro
    dibujarRectangulo(-640, 200, 1280, 60);
    glColor3fv(CONTORNO_NEGRO);
    dibujarRectanguloContorno(-640, 200, 1280, 60, 3.0f);

    // ========== BANCA ==========
    glColor3f(0.40f, 0.35f, 0.30f);
    dibujarRectangulo(-500, -180, 200, 30);
    glColor3fv(CONTORNO_NEGRO);
    dibujarRectanguloContorno(-500, -180, 200, 30, 2.0f);
    
    // patas de la banca
    glColor3f(0.30f, 0.25f, 0.22f);
    dibujarRectangulo(-480, -250, 15, 70);
    dibujarRectangulo(-340, -250, 15, 70);

    // ========== LETRERO "LABORATORIO DE ROBÓTICA" ==========
    glPushMatrix();
        glColor3f(1, 1, 1);
        dibujarRectangulo(50, 80, 150, 60);
        glColor3fv(CONTORNO_NEGRO);
        dibujarRectanguloContorno(50, 80, 150, 60, 3.0f);
        glColor3fv(CONTORNO_NEGRO);
        dibujarTextoCentrado(130, 115, "Laboratorio", GLUT_BITMAP_HELVETICA_18);
        dibujarTextoCentrado(130, 95, "de robótica", GLUT_BITMAP_HELVETICA_12);
    glPopMatrix();

    // ========== LETRERO RIUV ==========
    glPushMatrix();
        glColor3f(0.7f, 0.85f, 1.0f);
        dibujarRectangulo(-50, -50, 70, 40);
        glColor3fv(CONTORNO_NEGRO);
        dibujarRectanguloContorno(-50, -50, 70, 40, 2.0f);
        glColor3f(0.2f, 0.3f, 0.6f);
        dibujarTextoCentrado(-15, -25, "RIUV", GLUT_BITMAP_HELVETICA_12);
    glPopMatrix();

    // ========== PUERTA VERDE ==========
    glColor3fv(LAB_PUERTA);
    dibujarRectangulo(80, -200, 120, 270);
    glColor3fv(CONTORNO_NEGRO);
    dibujarRectanguloContorno(80, -200, 120, 270, 4.0f);

    // ventana de la puerta
    glColor3f(0.8f, 0.9f, 0.95f);
    dibujarRectangulo(110, -40, 30, 90);
    glColor3fv(CONTORNO_NEGRO);
    dibujarRectanguloContorno(110, -40, 30, 90, 2.0f);

    // perilla
    glColor3f(0.3f, 0.3f, 0.3f);
    dibujarCirculo(90, -70, 8, 15);

    // ========== DISPENSADOR MARINELA/BIMBO ==========

    if (texturaDispensador != 0) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texturaDispensador);
        glColor3fv(DISPENSADOR_AZUL);
        
        // Pared trasera completa con textura
        glBegin(GL_QUADS);
            glTexCoord2f(0.0f, 0.0f);
            glVertex2f(280, -200);     // ← Esquina inferior izquierda
            glTexCoord2f(1.0f, 0.0f);   // ← 6 repeticiones horizontales
            glVertex2f(410, -200);      // ← Esquina inferior derecha
            glTexCoord2f(1.0f, 1.0f);   // ← 3 repeticiones verticales
            glVertex2f(410, 80);       // ← Esquina superior derecha
            glTexCoord2f(0.0f, 1.0f);
            glVertex2f(280, 80);      // ← Esquina superior izquierda
        glEnd();
        
        glDisable(GL_TEXTURE_2D);
    } else {
        // Fallback si no hay textura
        glColor3fv(DISPENSADOR_AZUL);
        dibujarRectangulo(280, -200, 130, 280);
    }
    glColor3fv(CONTORNO_NEGRO);
    dibujarRectanguloContorno(280, -200, 130, 280, 3.0f);
    
    // letrero marinela
    glColor3f(0.8f, 0.2f, 0.3f);
    dibujarTextoCentrado(345, 55, "Marinela", GLUT_BITMAP_HELVETICA_12);
    
    // ========== ESCALERAS ==========
    glColor3f(0.75f, 0.75f, 0.72f);
    for (int i = 0; i < 6; i++) {
        float y = -200 + i * 50;
        float x = 450 + i * 30;
        dibujarRectangulo(x, y, 190 - i * 30, 45);
        glColor3fv(CONTORNO_NEGRO);
        dibujarRectanguloContorno(x, y, 190 - i * 30, 45, 2.0f);
        glColor3f(0.75f, 0.75f, 0.72f);
    }

    // ========== LÍNEA DEL PISO ==========
    glColor3fv(CONTORNO_NEGRO);
    glLineWidth(3.0f);
    glBegin(GL_LINES);
        glVertex2f(-640, -200);
        glVertex2f(640, -200);
    glEnd();

    // ========== PISO ==========
    if (texturaBanqueta != 0) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texturaBanqueta);
        glColor3f(1.0f, 1.0f, 1.0f);
        
        // Piso plano (sin perspectiva)
        glBegin(GL_QUADS);
            glTexCoord2f(0.0f, 0.0f);
            glVertex2f(-640, -360);
            
            glTexCoord2f(8.0f, 0.0f);  // 8 repeticiones horizontales
            glVertex2f(640, -360);
            
            glTexCoord2f(8.0f, 1.0f);  // 1 repetición vertical
            glVertex2f(640, -200);
            
            glTexCoord2f(0.0f, 1.0f);
            glVertex2f(-640, -200);
        glEnd();
        
        glDisable(GL_TEXTURE_2D);
    } else {
        glColor3f(0.80f, 0.78f, 0.75f);
        dibujarRectangulo(-640, -360, 1280, 160);
    }
    
}

//dibujar escena en oficina del dr marin
// dibujar escena en oficina del dr marin
void dibujarEscenaOficia() {
    // ========== PAREDES CON PERSPECTIVA ==========
    // Pared trasera blanca
    glColor3f(1.0f, 1.0f, 1.0f);
    dibujarRectangulo(-300, -150, 600, 400);
    glColor3fv(CONTORNO_NEGRO);
    dibujarRectanguloContorno(-300, -150, 600, 400, 3.0f);

    // Pared izquierda (trapecio)
    glColor3f(0.88f, 0.86f, 0.82f);
    glBegin(GL_QUADS);
        glVertex2f(-640, -360);
        glVertex2f(-300, -150);
        glVertex2f(-300, 250);
        glVertex2f(-640, 360);
    glEnd();
    glColor3fv(CONTORNO_NEGRO);
    glLineWidth(3.0f);
    glBegin(GL_LINE_LOOP);  // ← CAMBIAR GL_QUADS por GL_LINE_LOOP
        glVertex2f(-640, -360);
        glVertex2f(-300, -150);
        glVertex2f(-300, 250);
        glVertex2f(-640, 360);
    glEnd();

    // Pared derecha (trapecio)
    glColor3f(0.88f, 0.86f, 0.82f);
    glBegin(GL_QUADS);
        glVertex2f(640, -360);
        glVertex2f(300, -150);
        glVertex2f(300, 250);
        glVertex2f(640, 360);
    glEnd();
    glColor3fv(CONTORNO_NEGRO);
    glLineWidth(3.0f);
    glBegin(GL_LINE_LOOP);  // ← CAMBIAR GL_QUADS por GL_LINE_LOOP
        glVertex2f(640, -360);
        glVertex2f(300, -150);
        glVertex2f(300, 250);
        glVertex2f(640, 360);
    glEnd();

    // ========== PISO ==========
    glColor3f(0.70f, 0.68f, 0.65f);
    glBegin(GL_QUADS);
        glVertex2f(-640, -360);
        glVertex2f(-300, -150);
        glVertex2f(300, -150);
        glVertex2f(640, -360);
    glEnd();
    glColor3fv(CONTORNO_NEGRO);
    glLineWidth(3.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2f(-640, -360);
        glVertex2f(-300, -150);
        glVertex2f(300, -150);
        glVertex2f(640, -360);
    glEnd();

    // ========== ESCRITORIO ==========
    glColor3f(0.55f, 0.50f, 0.45f);
    dibujarRectangulo(-250, -200, 500, 80);
    glColor3f(0.45f, 0.38f, 0.32f);
    dibujarRectangulo(-250, -200, 500, 15);
    glColor3fv(CONTORNO_NEGRO);
    dibujarRectanguloContorno(-250, -200, 500, 80, 3.0f);

    // ========== iMAC (computadora de alumno) ==========
    // Base
    glColor3f(0.75f, 0.75f, 0.78f);
    dibujarRectangulo(-170, -120, 80, 10);
    
    // Soporte
    glColor3f(0.70f, 0.70f, 0.73f);
    dibujarRectangulo(-140, -110, 20, 40);

    // Pantalla
    glColor3f(0.20f, 0.20f, 0.22f); 
    dibujarRectangulo(-200, -70, 140, 110);
    glColor3f(0.85f, 0.85f, 0.88f);
    dibujarRectangulo(-195, -35, 130, 70);
    glColor3fv(CONTORNO_NEGRO);
    dibujarRectanguloContorno(-200, -70, 140, 110, 3.0f);  // ← CORREGIR ancho

    // Logo de Apple
    glColor3f(0.3f, 0.3f, 0.3f);
    dibujarCirculo(-130, -55, 8, 15);

    // ========== MACBOOK PRO del Dr. Marín ==========
    // Base
    glColor3f(0.72f, 0.72f, 0.75f);
    dibujarRectangulo(50, -125, 120, 8);
    
    // Pantalla levantada
    glColor3f(0.72f, 0.72f, 0.75f);
    glPushMatrix();
        glTranslatef(110, -117, 0);
        //glRotatef(15, 0, 0, 1);
        dibujarRectangulo(-55, 0, 110, 75);
        
        // Pantalla encendida (azul)
        if (texturaExamen != 0) {
            glEnable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, texturaExamen);
            glColor3f(1.0f, 1.0f, 1.0f);
            
            // pantalla con el examen
            glBegin(GL_QUADS);
                glTexCoord2f(0.0f, 0.0f);
                glVertex2f(-50, 5);      // ← Esquina inferior izquierda
                
                glTexCoord2f(1.0f, 0.0f);
                glVertex2f(50, 5);       // ← Esquina inferior derecha
                
                glTexCoord2f(1.0f, 1.0f);
                glVertex2f(50, 70);      // ← Esquina superior derecha
                
                glTexCoord2f(0.0f, 1.0f);
                glVertex2f(-50, 70);     // ← Esquina superior izquierda
            glEnd();
            
            glDisable(GL_TEXTURE_2D);
        } else {
            // Fallback si no hay textura
            glColor3f(0.15f, 0.35f, 0.55f);
            dibujarRectangulo(-50, 5, 100, 65);
        }

    glPopMatrix();
    
    // Contorno de la base
    glColor3fv(CONTORNO_NEGRO);
    dibujarRectanguloContorno(50, -125, 120, 8, 2.0f);

    // Etiqueta
    glColor3f(0.4f, 0.4f, 0.4f);
    dibujarTexto(60, -15, "Laptop del Dr. Marin", GLUT_BITMAP_HELVETICA_12);
}
/* ============================================================================
 * subventana del menú
 * ============================================================================ */

void dibujarBotonMenu(float x, float y, float ancho, float alto, 
                      const char* texto, int indice, int seleccionado) {
    // fondo del botón
    if (seleccionado) {
        glColor3f(0.2f, 0.9f, 0.2f);  // Verde brillante cuando está seleccionado
    } else {
        glColor3f(0.2f, 0.5f, 0.2f);  // Verde oscuro normal
    }
    dibujarRectangulo(x, y, ancho, alto);
    
    // borde más grueso si está seleccionado
    if (seleccionado) {
        glColor3f(1.0f, 1.0f, 1.0f);  // Blanco
        dibujarRectanguloContorno(x, y, ancho, alto, 3.0f);
    } else {
        glColor3f(0.1f, 0.3f, 0.1f);  // Verde muy oscuro
        dibujarRectanguloContorno(x, y, ancho, alto, 2.0f);
    }
    
    // texto
    glColor3f(1.0f, 1.0f, 1.0f);
    dibujarTextoCentrado(x + ancho/2, y + alto/2 - 5, texto, GLUT_BITMAP_HELVETICA_12);
}
void reiniciarPose() {
    anguloAntenaIzq = 0.0f;
    anguloAntenaDer = 0.0f;
    anguloBrazoIzq = 45.0f;
    anguloCodoIzq = 0.0f;
    anguloBrazoDer = -45.0f;
    anguloCodoDer = 0.0f;
    anguloCaderaIzq = 0.0f;
    anguloRodillaIzq = 0.0f;
    anguloCaderaDer = 0.0f;
    anguloRodillaDer = 0.0f;
    pupilaPosX = 0.0f;
    pupilaPosY = 0.0f;
    anguloCeja = 0.0f;
    ojoEntrecerrado = 0.0f;
    bocaAbierta = 0.0f;
    karenAmplitudOnda = 0.0f;
    animacionActual = 0;
    tiempoAnimacion = 0.0f;
}


void mostrarSubventanaMenu() {
    glClearColor(0.15f, 0.2f, 0.15f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, MENU_ANCHO, 0, MENU_ALTO);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    
    // título
    glColor3f(0.2f, 0.9f, 0.2f);
    dibujarTextoCentrado(MENU_ANCHO/2, MENU_ALTO - 25, "MENU", GLUT_BITMAP_HELVETICA_18);
    
    // botones
    float anchoBoton = 160;
    float altoBoton = 35;
    float xBoton = (MENU_ANCHO - anchoBoton) / 2;
    
    dibujarBotonMenu(xBoton, MENU_ALTO - 60, anchoBoton, altoBoton, 
                     "Timeline Auto", 0, botonSeleccionado == 0);  // ← NUEVO
    dibujarBotonMenu(xBoton, MENU_ALTO - 95, anchoBoton, altoBoton, 
                     "Pausar", 1, botonSeleccionado == 1);
    dibujarBotonMenu(xBoton, MENU_ALTO - 130, anchoBoton, altoBoton, 
                     "Reiniciar", 2, botonSeleccionado == 2);
    dibujarBotonMenu(xBoton, MENU_ALTO - 165, anchoBoton, altoBoton, 
                     "Cambiar Escena", 3, botonSeleccionado == 3);
    dibujarBotonMenu(xBoton, MENU_ALTO - 200, anchoBoton, altoBoton, 
                     "Salir", 4, botonSeleccionado == 4);
    
    // estado actual
    // Estado
    glColor3f(0.8f, 0.8f, 0.2f);
    char estado[64];
    if (modoAutomatico) {
        sprintf(estado, "MODO: TIMELINE");
    } else if (animacionPausada) {
        sprintf(estado, "MODO: PAUSADO");
    } else {
        sprintf(estado, "MODO: MANUAL");
    }
    dibujarTextoCentrado(MENU_ANCHO/2, 25, estado, GLUT_BITMAP_HELVETICA_10);
    
    // Tiempo del timeline
    if (modoAutomatico) {
        char tiempo[64];
        sprintf(tiempo, "%.1f / %.0f seg", tiempoAnimacion, duracionTotal);
        glColor3f(0.2f, 1.0f, 0.2f);
        dibujarTextoCentrado(MENU_ANCHO/2, 10, tiempo, GLUT_BITMAP_HELVETICA_10);
    }
    glutSwapBuffers();
}

void clickMenuMouse(int boton, int estado, int x, int y) {
    if (boton == GLUT_LEFT_BUTTON && estado == GLUT_DOWN) {
        // invertir y porque opengl tiene y invertido
        int yInvertido = MENU_ALTO - y;
        
        float anchoBoton = 160;
        float altoBoton = 35;
        float xBoton = (MENU_ANCHO - anchoBoton) / 2;
        
        // verificar cada botón
        if (x >= xBoton && x <= xBoton + anchoBoton) {
            // Botón 0: Timeline Auto
            if (yInvertido >= MENU_ALTO - 60 && yInvertido <= MENU_ALTO - 25) {
                modoAutomatico = !modoAutomatico;
                if (modoAutomatico) {
                    tiempoTimeLine = 0.0f;
                    timelineTerminado = 0;
                    animacionPausada = 0;
                    printf("=== TIMELINE AUTOMATICO INICIADO ===\n");
                } else {
                    printf("Timeline automatico DETENIDO\n");
                }
            }
            // Botón 1: Pausar
            else if (yInvertido >= MENU_ALTO - 95 && yInvertido <= MENU_ALTO - 60) {
                animacionPausada = !animacionPausada;
                printf("%s\n", animacionPausada ? "PAUSADO" : "REANUDADO");
            }
            // Botón 2: Reiniciar
            else if (yInvertido >= MENU_ALTO - 130 && yInvertido <= MENU_ALTO - 95) {
                reiniciarPose();
                planktonPosX = -150.0f;
                karenPosX = 200.0f;
                tiempoTimeLine = 0.0f;
                modoAutomatico = 0;
                timelineTerminado = 0;
                strcpy(dialogoActual, "");
                printf("REINICIADO\n");
            }
            // Botón 3: Cambiar Escena
            else if (yInvertido >= MENU_ALTO - 165 && yInvertido <= MENU_ALTO - 130) {
                if (!modoAutomatico) {
                    escenaActual = (escenaActual % 3) + 1;
                    printf("Escena cambiada a: %d\n", escenaActual);
                } else {
                    printf("No se puede cambiar escena en modo automatico\n");
                }
            }
            // Botón 4: Salir
            else if (yInvertido >= MENU_ALTO - 200 && yInvertido <= MENU_ALTO - 165) {
                printf("Cerrando programa...\n");
                exit(0);
            }
        }
        
        glutSetWindow(subventanaMenu);
        glutPostRedisplay();
        glutSetWindow(ventanaPrincipal);
        glutPostRedisplay();
    }
}
void movimientoMenuMouse(int x, int y) {
    int yInvertido = MENU_ALTO - y;
    float anchoBoton = 160;
    float altoBoton = 35;
    float xBoton = (MENU_ANCHO - anchoBoton) / 2;
    
    botonSeleccionado = -1;
    
    if (x >= xBoton && x <= xBoton + anchoBoton) {
        // Botón 0: Timeline Auto (y: MENU_ALTO - 60 a MENU_ALTO - 25)
        if (yInvertido >= MENU_ALTO - 60 && yInvertido <= MENU_ALTO - 25) {
            botonSeleccionado = 0;
        }
        // Botón 1: Pausar (y: MENU_ALTO - 95 a MENU_ALTO - 60)
        else if (yInvertido >= MENU_ALTO - 95 && yInvertido <= MENU_ALTO - 60) {
            botonSeleccionado = 1;
        }
        // Botón 2: Reiniciar (y: MENU_ALTO - 130 a MENU_ALTO - 95)
        else if (yInvertido >= MENU_ALTO - 130 && yInvertido <= MENU_ALTO - 95) {
            botonSeleccionado = 2;
        }
        // Botón 3: Cambiar Escena (y: MENU_ALTO - 165 a MENU_ALTO - 130)
        else if (yInvertido >= MENU_ALTO - 165 && yInvertido <= MENU_ALTO - 130) {
            botonSeleccionado = 3;
        }
        // Botón 4: Salir (y: MENU_ALTO - 200 a MENU_ALTO - 165)
        else if (yInvertido >= MENU_ALTO - 200 && yInvertido <= MENU_ALTO - 165) {
            botonSeleccionado = 4;
        }
    }
    
    glutPostRedisplay();
}
/* ============================================================================
 * funciones de animación
 * ============================================================================ */

void animCaminar() {
    float t = tiempoAnimacion * 6.0f;
    
    anguloCaderaIzq = sin(t) * 25.0f;
    anguloCaderaDer = sin(t + PI) * 25.0f;
    anguloRodillaIzq = (sin(t) > 0) ? sin(t) * 20.0f : 0.0f;
    anguloRodillaDer = (sin(t + PI) > 0) ? sin(t + PI) * 20.0f : 0.0f;
    
    anguloBrazoIzq = 45.0f + sin(t + PI) * 20.0f;
    anguloBrazoDer = -45.0f + sin(t) * 20.0f;
    
    anguloAntenaIzq = sin(t * 2) * 8.0f;
    anguloAntenaDer = sin(t * 2 + 0.5f) * 8.0f;
    
    /*planktonPosX += 1.5f;
    if (planktonPosX > 500) planktonPosX = -500;
    
    planktonPosY = -50 + fabs(sin(t * 2)) * 10;*/
}

void animSaludar() {
    float t = tiempoAnimacion * 5.0f;
    
    anguloBrazoDer = -120.0f;
    anguloCodoDer = 30.0f + sin(t) * 30.0f;
    
    pupilaPosX = 0.5f;
    pupilaPosY = 0.3f;
    anguloCeja = 10.0f;
    
    anguloAntenaIzq = sin(t) * 10.0f;
    anguloAntenaDer = sin(t + 0.5f) * 10.0f;
    
    bocaAbierta = 0.3f + sin(t * 2) * 0.1f;
}

void animEnojado() {
    float t = tiempoAnimacion * 8.0f;
    
    anguloBrazoIzq = 120.0f + sin(t) * 10.0f;
    anguloBrazoDer = -120.0f + sin(t + PI) * 10.0f;
    anguloCodoIzq = -30.0f;
    anguloCodoDer = -30.0f;
    
    anguloCeja = -25.0f;
    ojoEntrecerrado = 0.3f;
    pupilaPosX = 0.0f;
    pupilaPosY = -0.2f;
    
    bocaAbierta = 0.5f + sin(t * 3) * 0.3f;
    
    anguloAntenaIzq = -10 + sin(t * 5) * 5;
    anguloAntenaDer = 10 + sin(t * 5) * 5;
}

void animKarenHabla() {
    float t = tiempoAnimacion * 4.0f;
    
    karenAmplitudOnda = 0.5f + sin(t * 0.5f) * 0.3f;
    karenFaseOnda = tiempoAnimacion * 8.0f;
    
    pupilaPosX = 1.0f;
    pupilaPosY = 0.2f;
    anguloCeja = 5.0f;
    
    anguloAntenaIzq = sin(t * 2) * 5.0f;
    anguloAntenaDer = sin(t * 2) * 5.0f;
}


void animSaltar() {
    float t = tiempoAnimacion * 4.0f;
    float faseSalto = fmod(t, 2.0f * PI);
    
    if (faseSalto < PI) {
        // SOLO modificar planktonPosY (el salto vertical)
        // NO tocar planktonPosX (lo maneja la interpolación del timeline)
        
        // Si está en modo automático, NO sobrescribir planktonPosY base
        if (!modoAutomatico) {
            planktonPosY = -50 + sin(faseSalto) * 120.0f;
        } else {
            // En modo automático, solo agregar el salto ENCIMA de la posición base
            float saltoExtra = sin(faseSalto) * 120.0f;
            // La posición Y ya fue ajustada por escena, solo sumar el salto
            planktonPosY += saltoExtra;
        }
        
        anguloBrazoIzq = 150.0f;
        anguloBrazoDer = -150.0f;
        
        anguloCaderaIzq = 30.0f;
        anguloCaderaDer = 30.0f;
        anguloRodillaIzq = 60.0f;
        anguloRodillaDer = 60.0f;
        
        anguloCeja = 15.0f;
        bocaAbierta = 0.6f;
    } else {
        // Fase de aterrizaje
        if (!modoAutomatico) {
            planktonPosY = -50.0f;
        }
        // En modo automático, ya tiene la posición correcta de la escena
        
        anguloBrazoIzq = 60.0f;
        anguloBrazoDer = -60.0f;
        anguloCaderaIzq = -15.0f;
        anguloCaderaDer = -15.0f;
        anguloRodillaIzq = 20.0f;
        anguloRodillaDer = 20.0f;
        
        anguloCeja = -5.0f;
        bocaAbierta = 0.1f;
    }
    
    anguloAntenaIzq = -planktonPosY * 0.15f;
    anguloAntenaDer = -planktonPosY * 0.15f;
}
/* ============================================================================
 * callbacks principales
 * ============================================================================ */

void actualizar(int valor) {
    if (!animacionPausada) {
        //modo autom
        if(modoAutomatico){
            tiempoTimeLine += 0.016f; //16ms por frame
            //buscar el evento actual segun el tiempo
            eventoActual = buscarEventoActual(eventoInicio, tiempoTimeLine) ;

            if(eventoActual != NULL){
                // ========== INTERPOLACIÓN SUAVE ENTRE POSICIONES ==========
                // Calcular progreso dentro del evento actual (0.0 a 1.0)
                float tiempoEnEvento = tiempoTimeLine - eventoActual->tiempoInicio;
                float progreso = tiempoEnEvento / eventoActual->duracion;
                
                // Limitar progreso entre 0 y 1
                if (progreso < 0.0f) progreso = 0.0f;
                if (progreso > 1.0f) progreso = 1.0f;
                
                // Buscar el siguiente evento para interpolar
                struct EventoTimeLine* eventoSiguiente = eventoActual->siguiente;
                
                if (eventoSiguiente != NULL && progreso < 1.0f && eventoSiguiente->escena) {
                    // INTERPOLAR posiciones entre evento actual y siguiente
                    planktonPosX = eventoActual->planktonPosX + 
                                   (eventoSiguiente->planktonPosX - eventoActual->planktonPosX) * progreso;
                    
                    karenPosX = eventoActual->karenPosX + 
                                (eventoSiguiente->karenPosX - eventoActual->karenPosX) * progreso;
                    
                    // Rotar ruedas de Karen según velocidad
                    float velocidadKaren = (eventoSiguiente->karenPosX - eventoActual->karenPosX) / eventoActual->duracion;
                    karenRotacionRuedas += velocidadKaren * 0.5f;

                    float velocidadPlankton =0.0f;
                    if(eventoSiguiente != NULL){
                        velocidadPlankton = (eventoSiguiente->planktonPosX - eventoActual->planktonPosX) / eventoActual->duracion;
                    }

                    // Si se mueve horizontalmente, activar animación de caminar
                    if (fabs(velocidadPlankton) > 1.0f && animacionActual != 5 && tiempoTimeLine<115.0f) { 
                        
                        // Animar piernas mientras camina
                        float t = tiempoTimeLine * 6.0f;
                        anguloCaderaIzq = sin(t) * 15.0f;
                        anguloCaderaDer = sin(t + PI) * 15.0f;
                        anguloRodillaIzq = (sin(t) > 0) ? sin(t) * 10.0f : 0.0f;
                        anguloRodillaDer = (sin(t + PI) > 0) ? sin(t + PI) * 10.0f : 0.0f;
                        
                        // Animar brazos
                        anguloBrazoIzq = 45.0f + sin(t + PI) * 15.0f;
                        anguloBrazoDer = -45.0f + sin(t) * 15.0f;
                        
                        // Pequeño rebote al caminar
                        float rebote = fabs(sin(t * 2)) * 5;
                        planktonPosY = planktonPosYPasillo + rebote;  // ← Ajustar según escena más abajo
                    }
                    
                } else {
                    // Si no hay siguiente evento, usar posición fija del evento actual
                    planktonPosX = eventoActual->planktonPosX;
                    karenPosX = eventoActual->karenPosX;
                }
                
                // Aplicar escena y animación del evento actual
                escenaActual = eventoActual->escena;
                animacionActual = eventoActual->animacion;

                // Ajustar posiciones Y según la escena
                if (escenaActual == 1) {
                    planktonPosY = planktonPosYPasillo;
                    karenPosY = karenPosYPasillo;
                } else if (escenaActual == 2) {
                    planktonPosY = planktonPosYLab;
                    karenPosY = karenPosYLab;
                } else if(escenaActual == 3){
                    planktonPosY = planktonPosYOficina;
                    karenPosY = karenPosYOficina;
                }

                // Actualizar diálogo (solo al inicio del evento)
                if (tiempoEnEvento < 0.05f) { // Primeros 50ms del evento
                    strcpy(dialogoActual, eventoActual->dialogo);
                    tiempoDialogo = 0.0f;
                }
            }

            if (tiempoTimeLine >= 110.0f && tiempoTimeLine < duracionTotal) {
                mostrarArbolKaren = 1;
            } else {
                mostrarArbolKaren = 0;
            }
            //verificar si termino el timeline 2min
            if(tiempoTimeLine>duracionTotal){
                timelineTerminado=1;
                modoAutomatico=0; //detener modo automatico
                mostrarArbolKaren = 0; // ocultar árbol al terminar el timeline
                printf("Timeline terminado.\n");

                animacionActual =0; //detener animacion
                reiniciarPose();
                printf("Timeline terminado.\n");
            }
        }
        tiempoAnimacion += 0.016f;
        tiempoDialogo+= 0.016f;

        
        switch (animacionActual) {
            case 1: animCaminar(); break;
            case 2: animSaludar(); break;
            case 3: animEnojado(); break;
            case 4: animKarenHabla(); break;
            case 5: animSaltar(); break;
        }
        
        // actualizar rotación de ruedas de karen si se mueve
        if (fabs(karenVelocidad) > 0.1f) {
            karenRotacionRuedas += karenVelocidad * 2.0f;
            karenPosX += karenVelocidad;
            karenVelocidad *= 0.95f;  // fricción
        }
    }
    
    glutSetWindow(ventanaPrincipal);
    glutPostRedisplay();
    
    if (mostrarMenu) {
        glutSetWindow(subventanaMenu);
        glutPostRedisplay();
    }
    
    glutTimerFunc(16, actualizar, 0);
}

void mostrar() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();
    
    // dibujar escena según la actual
    switch (escenaActual) {
        case 1: dibujarEscenaPasillo(); break;
        case 2: dibujarEscenaLaboratorio(); break;
        case 3: dibujarEscenaOficia(); break;
    }
    
    dibujarKaren();
    dibujarPlankton();
    
    // información en pantalla
    glColor3f(1.0f, 1.0f, 1.0f);
    dibujarTexto(-430, 300, "EL ROBO DE LA FORMULA RECURSIVA", GLUT_BITMAP_HELVETICA_18);
    
    //barra de progreso
    if(modoAutomatico){
        //fondo de la barra

        glColor3f(0.2f,0.2f,0.2f); //gris oscuro
        dibujarRectangulo(-400,-330,800,20);

        float progreso = (tiempoTimeLine / duracionTotal) * 800.0f;
        glColor3f(0.0f,0.8f,0.0f); //verde
        dibujarRectangulo(-400,-330,progreso,20);

        //contorno
        glColor3f(1.0f,1.0f,1.0f); //blanco
        dibujarRectanguloContorno(-400,-330,800,20,2.0f);

        //tiempo transcurrido
        char tiempoStr[64];
        sprintf(tiempoStr, "%.1f / %.0f seg", tiempoTimeLine, duracionTotal);
        glColor3f(1.0f,1.0f,1.0f); //blanco
        dibujarTextoCentrado(0,-345,tiempoStr,GLUT_BITMAP_HELVETICA_12);
    }
    //dialogos
    if (strlen(dialogoActual) > 0 && tiempoDialogo< duracionDialogo){
        //fondo semi-transparente
        glColor4f(0.0f,0.0f,0.0f,0.7f);
        dibujarRectangulo(-420,-280,840,60);

        //borde
        glColor3f(1.0f,1.0f,1.0f);
        dibujarRectanguloContorno(-420,-280,840,60,2.0f);
        //texto
        glColor3f(1.0f,1.0f,1.0f);
        dibujarTextoCentrado(0,-240,dialogoActual,GLUT_BITMAP_HELVETICA_18);

    }
    //info de control
    glColor3f(0.0f,0.0f,0.0f);
    char info[128];
    if (modoAutomatico) {
        sprintf(info, "MODO AUTO | Escena: %d | T: %.1fs", 
                escenaActual, tiempoAnimacion);
    } else {
        sprintf(info, "Escena: %d | Anim: %d | ESPACIO: Timeline AUTO | M: Menu", 
                escenaActual, animacionActual);
    }
    dibujarTexto(50, 300, info, GLUT_BITMAP_HELVETICA_18);

    // Mensaje de finalización
    if (timelineTerminado) {
        glColor4f(0.0f, 0.0f, 0.0f, 0.8f);
        dibujarRectangulo(-300, -50, 600, 100);
        
        glColor3f(0.2f, 1.0f, 0.2f);
        dibujarRectanguloContorno(-300, -50, 600, 100, 4.0f);
        
        glColor3f(1.0f, 1.0f, 1.0f);
        dibujarTextoCentrado(0, 20, "¡MISION CUMPLIDA!", GLUT_BITMAP_HELVETICA_18);
        dibujarTextoCentrado(0, -10, "Presiona R para reiniciar", GLUT_BITMAP_HELVETICA_12);
    }
    
    glutSwapBuffers();
}

void redimensionar(int w, int h) {
    if (h == 0) h = 1;
    
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    
    float aspecto = (float)w / (float)h;
    if (aspecto >= 1.0f) {
        gluOrtho2D(-450 * aspecto, 450 * aspecto, -350, 350);
    } else {
        gluOrtho2D(-450, 450, -350 / aspecto, 350 / aspecto);
    }
    
    glMatrixMode(GL_MODELVIEW);
}

void teclado(unsigned char tecla, int x, int y) {
    switch (tecla) {
        /*case '1':
            reiniciarPose();
            animacionActual = 1;
            printf("animacion: caminar\n");
            break;
        case '2':
            reiniciarPose();
            animacionActual = 2;
            printf("animacion: saludar\n");
            break;
        case '3':
            reiniciarPose();
            animacionActual = 3;
            printf("animacion: enojado\n");
            break;
        case '4':
            reiniciarPose();
            animacionActual = 4;
            printf("animacion: karen habla\n");
            break;
        case '5':
            reiniciarPose();
            animacionActual = 5;
            printf("animacion: saltar\n");
            break;*/
        case '1': case '2': case '3': case '4': case '5':
            if(!modoAutomatico){
                reiniciarPose();
                animacionActual = tecla - '0';
                printf("animacion: %d\n", animacionActual);
            }
            break;
            

        case ' ':
            if(!modoAutomatico){
                //iniciar modo automatico
                modoAutomatico = 1;
                tiempoTimeLine = 0.0f;
                timelineTerminado = 0;
                animacionPausada = 0;
                printf("Iniciando modo automatico...\n");
            }else{
                animacionPausada = !animacionPausada;
                printf("animacion %s\n", animacionPausada ? "pausada" : "reanudada");
            }
            
            break;
        case 'p': case 'P':
            // Pausar/reanudar (alternativa)
            animacionPausada = !animacionPausada;
            printf("%s\n", animacionPausada ? "Pausado" : "Reanudado");
            break;

        case 'r': case 'R':
            // Reiniciar todo
            reiniciarPose();
            planktonPosX = -150.0f;
            planktonPosY = -50.0f;
            karenPosX = 200.0f;
            tiempoTimeLine = 0.0f;
            modoAutomatico = 0;
            timelineTerminado = 0;
            mostrarArbolKaren = 0;
            strcpy(dialogoActual, "");
            printf("Reiniciado\n");
            break;
            
        case 't': case 'T':
            // Activar/desactivar modo timeline
            modoAutomatico = !modoAutomatico;
            if (modoAutomatico) {
                tiempoTimeLine = 0.0f;
                printf("Modo TIMELINE activado\n");
            } else {
                printf("Modo MANUAL activado\n");
            }
            break;
        case 'm': case 'M':
            mostrarMenu = !mostrarMenu;
            if (mostrarMenu) {
                glutSetWindow(subventanaMenu);
                glutShowWindow();
            } else {
                glutSetWindow(subventanaMenu);
                glutHideWindow();
            }
            glutSetWindow(ventanaPrincipal);
            printf("menu %s\n", mostrarMenu ? "visible" : "oculto");
            break;
            
        case 'a': case 'A':
            if (!modoAutomatico) {  // Solo en modo manual
                karenVelocidad = -5.0f;
            }
            break;
            
        case 'd': case 'D':
            if (!modoAutomatico) {
                karenVelocidad = 5.0f;
            }
            break;
            
        case 'e': case 'E':
            if (!modoAutomatico) {  // Solo en modo manual
                escenaActual = (escenaActual % 3) + 1;
                printf("Escena: %d\n", escenaActual);
            }
            break;
        case 27:  // ESC
            exit(0);
            break;
    }
    glutPostRedisplay();
}

void teclasEspeciales(int tecla, int x, int y) {
    switch (tecla) {
        case GLUT_KEY_LEFT:
            planktonPosX -= 10.0f;
            break;
        case GLUT_KEY_RIGHT:
            planktonPosX += 10.0f;
            break;
        case GLUT_KEY_UP:
            planktonPosY += 10.0f;
            break;
        case GLUT_KEY_DOWN:
            planktonPosY -= 10.0f;
            break;
    }
    glutPostRedisplay();
}

void inicializarHistoria() {
    printf("\n=== CREANDO TIMELINE DE LA HISTORIA ===\n");
    
    // CONTEXTO GEOGRÁFICO:
    // - Escena 1 (PASILLO): Pasillo de la facultad de ingeniería
    // - Escena 2 (LABORATORIO): Laboratorio de robótica (aquí está el cubículo del Dr. Marín)
    // - Escena 3 (OFICINA): Oficina del Dr. Marín (DENTRO del laboratorio)
    
    // ========== ACTO 1: EL PLAN EN EL PASILLO (0-30s) ==========
    
    // Escena inicial - Plankton entra caminando
    agregarEvento(&eventoInicio, crearEvento(
        0.0f, 5.0f, 1, 1,
        "Facultad de Ingenieria. Plankton ha reprobado 47 veces...",
        -400.0f, -50.0f,      // Plankton empieza muy a la izquierda
        -250.0f, 50.0f        // Karen adelante esperando
    ));
    
    // Plankton llega donde está Karen y se detiene para hablar
    agregarEvento(&eventoInicio, crearEvento(
        5.0f, 5.0f, 1, 3,
        "Plankton: '47 VECES Karen! He reprobado Estructuras de Datos!'",
        -250.0f, -50.0f,      // Plankton llega y se detiene
        -100.0f, 50.0f        // Karen está 150 unidades a la derecha
    ));
    
    // Diálogo - AMBOS ESTÁTICOS (misma posición que antes)
    agregarEvento(&eventoInicio, crearEvento(
        10.0f, 5.0f, 1, 4,
        "Karen: 'Quiza si estudiaras en lugar de quejarte...'",
        -250.0f, -50.0f,      // Plankton NO se mueve
        -100.0f, 50.0f        // Karen NO se mueve
    ));
    
    // Plankton se enoja - MISMA POSICIÓN
    agregarEvento(&eventoInicio, crearEvento(
        15.0f, 5.0f, 1, 3,
        "Plankton: 'Tengo un plan mejor! Robare la formula del Dr. Marin!'",
        -250.0f, -50.0f,      // Sigue en el mismo lugar enojado
        -100.0f, 50.0f        // Karen sigue igual
    ));
    
    // Karen responde - ESTÁTICOS
    agregarEvento(&eventoInicio, crearEvento(
        20.0f, 5.0f, 1, 4,
        "Karen: 'Su formula de Arboles Binarios? Eso es una locura.'",
        -250.0f, -50.0f,      // Sin movimiento
        -100.0f, 50.0f        // Sin movimiento
    ));
    
    // Ahora SÍ caminan hacia el laboratorio
    agregarEvento(&eventoInicio, crearEvento(
        25.0f, 5.0f, 1, 1,
        "Plankton: 'Vamos al laboratorio. Su cubiculo esta ahi.'",
        400.0f, -50.0f,      // Empieza desde donde estaba
        300.0f, 50.0f        // Karen lo sigue
    ));
    
    // ========== ACTO 2: INFILTRACIÓN AL LABORATORIO (30-60s) ==========
    
    // Llegan al laboratorio - entran caminando
    agregarEvento(&eventoInicio, crearEvento(
        30.0f, 5.0f, 2, 1,
        "Llegan al Laboratorio de Robotica...",
        -400.0f, -100.0f , 
        -450.0f, -100.0f    
    ));
    
    // Se detienen para hablar
    agregarEvento(&eventoInicio, crearEvento(
        35.0f, 5.0f, 2, 0,
        "Plankton: 'Debemos ser sigilosos...'",
        -300.0f, -200.0f,     // Se detuvo
        -150.0f, -100.0f      // Karen se detuvo a su lado
    ));
    
    // Diálogo estático
    agregarEvento(&eventoInicio, crearEvento(
        40.0f, 5.0f, 2, 4,
        "Karen: 'El cubiculo del Dr. Marin esta al fondo.'",
        -300.0f, -200.0f,     // ESTÁTICO
        -150.0f, -100.0f      // ESTÁTICO
    ));
    
    // Avanzan evitando a los de servicio social
    agregarEvento(&eventoInicio, crearEvento(
        45.0f, 5.0f, 2, 1,
        "Avanzan sigilosamente, evitando a los alumnos de servicio social...",
        -300.0f, -100.0f,     // Empieza desde donde estaba
        -150.0f, -100.0f      // Karen sigue
    ));
    
    // Llegan cerca de la oficina
    agregarEvento(&eventoInicio, crearEvento(
        50.0f, 5.0f, 2, 0,
        "Plankton: 'Ahi dentro esta la puerta de su oficina!'",
        -50.0f, -100.0f,      // Llegaron más adelante
        100.0f, -100.0f       // Karen a su lado
    ));
    
    // Se acercan a la puerta
    agregarEvento(&eventoInicio, crearEvento(
        55.0f, 5.0f, 2, 1,
        "Se acercan a la oficina dentro del laboratorio...",
        -50.0f, -100.0f,      // Desde donde estaban
        100.0f, -100.0f
    ));
    
    // ========== ACTO 3: DENTRO DE LA OFICINA (60-90s) ==========
    
    // Entran a la oficina
    agregarEvento(&eventoInicio, crearEvento(
        60.0f, 5.0f, 3, 1,
        "Entran a la oficina del Dr. Marin...",
        -400.0f, -150.0f,     // Plankton entra por la izquierda
        -250.0f, -50.0f       // Karen entra
    ));
    
    // Ve la computadora - se detiene emocionado
    agregarEvento(&eventoInicio, crearEvento(
        65.0f, 5.0f, 3, 2,
        "Plankton: 'Ahi esta su computadora! La formula debe estar ahi!'",
        -250.0f, -150.0f,     // Se detuvo
        -100.0f, -50.0f       // Karen a su lado
    ));
    
    // Se acerca a la computadora
    agregarEvento(&eventoInicio, crearEvento(
        70.0f, 5.0f, 3, 1,
        "Plankton se acerca a la computadora...",
        -250.0f, -150.0f,
        -100.0f, -50.0f
    ));
    
    // Intenta la contraseña - ESTÁTICO frente a la compu
    agregarEvento(&eventoInicio, crearEvento(
        75.0f, 5.0f, 3, 0,
        "Plankton: 'Tiene contrasena! Probemos... listas_y_colas_123'",
        -50.0f, -150.0f,      // Llegó a la computadora
        160.0f, -50.0f        // Karen observa desde atrás
    ));
    
    // Funciona - se emociona EN EL MISMO LUGAR
    agregarEvento(&eventoInicio, crearEvento(
        80.0f, 5.0f, 3, 5,
        "Plankton: 'FUNCIONO! Ahora copiare la formula de grafos y...'",
        -50.0f, -150.0f,      // MISMO LUGAR - salta de emoción
        160.0f, -50.0f        // Karen sigue igual
    ));
    
    // Karen interrumpe
    agregarEvento(&eventoInicio, crearEvento(
        85.0f, 5.0f, 3, 4,
        "Karen: 'Plankton... tengo que decirte algo.'",
        -50.0f, -150.0f,      // ESTÁTICO
        140.0f, -50.0f        // ESTÁTICO
    ));
    
    // ========== ACTO 4: EL GIRO INESPERADO (90-120s) ==========
    
    // Plankton confundido - MISMO LUGAR
    agregarEvento(&eventoInicio, crearEvento(
        90.0f, 5.0f, 3, 0,
        "Plankton: 'Que pasa Karen? Estoy a punto de lograrlo!'",
        -50.0f, -150.0f,      // No se mueve
        140.0f, -50.0f
    ));
    
    // Karen revela la verdad
    agregarEvento(&eventoInicio, crearEvento(
        95.0f, 5.0f, 3, 4,
        "Karen: 'Yo SOY la formula, Plankton. Siempre lo fui.'",
        -50.0f, -150.0f,      // ESTÁTICO - escuchando
        140.0f, -50.0f
    ));
    
    // Plankton en shock
    agregarEvento(&eventoInicio, crearEvento(
        100.0f, 5.0f, 3, 0,
        "Plankton: '...Que?'",
        -50.0f, -150.0f,      // Paralizado de la impresión
        130.0f, -50.0f
    ));
    
    // Karen explica
    agregarEvento(&eventoInicio, crearEvento(
        105.0f, 5.0f, 3, 4,
        "Karen: 'Tengo todos los algoritmos. Colas, pilas, arboles B+...'",
        -50.0f, -150.0f,      // ESTÁTICO
        130.0f, -50.0f
    ));
    
    // Karen da la lección
    agregarEvento(&eventoInicio, crearEvento(
        110.0f, 5.0f, 3, 4,
        "Karen: 'Pero nunca me preguntaste. Solo tenias que pedir ayuda.'",
        -50.0f, -150.0f,
        130.0f, -50.0f
    ));
    
    // Final - Plankton aprende
    agregarEvento(&eventoInicio, crearEvento(
        115.0f, 5.0f, 1, 1,
        "Plankton estudia mientras Karen le explica... FIN",
        -50.0f, -150.0f,      // Juntos estudiando
        100.0f, -50.0f
    ));

    agregarEvento(&eventoInicio, crearEvento(
        120.0f, 0.1f, 1, 0, //animacion 0 estática 
        "FIN",
        -50.0f, -50.0f,
        100.0f, 50.0f
    ));
    
    printf("Timeline creado: El Robo de la Formula Recursiva\n");
    printf("Duracion total: 120 segundos (2:00 min)\n");
    printf("=========================================\n\n");
}

//inicializacion

void inicializar() {
    glClearColor(COLOR_FONDO[0], COLOR_FONDO[1], COLOR_FONDO[2], 1.0f);
    
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    glEnable(GL_LINE_SMOOTH);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);

    
    // crear textura del piso
    texturaPiso = cargarTextura("textura1.jpg");
    //texturaParedLab= cargarTextura("textura4.jpg");
    texturaParedLab = cargarTextura("textura3.jpg");
    printf("  texturaParedLab ID: %u\n", texturaParedLab);  // ← AGREGAR
    
    if (texturaParedLab == 0) {
        printf("  ERROR: texturaParedLab NO se cargó!\n");
    }

    texturaBanqueta = cargarTextura("banqueta.jpg");
    texturaDispensador = cargarTextura("bimboo.jpg");
    texturaExamen = cargarTextura("examen.jpg");
    texturaPasto = cargarTextura("pastoo.jpg");
    texturaArbol= cargarTextura("arbol.jpg");
    if (texturaArbol == 0) {
        printf("ERROR: No se pudo cargar arbol.jpg\n");
    } else {
        printf("Textura del arbol cargada correctamente (ID: %u)\n", texturaArbol);
    }

    inicializarHistoria();
    
    printf("\n");
    printf("=============================================\n");
    printf("  EL ROBO DE LA FORMULA RECURSIVA\n");
    printf("  proyecto final - graficacion\n");
    printf("=============================================\n");
    printf("\n");
    printf("CONTROLES:\n");
    printf("  ESPACIO  - Iniciar timeline automatico\n");
    printf("  P        - Pausar/reanudar\n");
    printf("  R        - Reiniciar\n");
    printf("  T        - Alternar modo manual/auto\n");
    printf("  M        - Mostrar/ocultar menu\n");
    printf("  ESC      - Salir\n");
    printf("\n");
    printf("Modo manual:\n");
    printf("  1-5      - Animaciones\n");
    printf("  Flechas  - Mover Plankton\n");
    printf("  A/D      - Mover Karen\n");
    printf("  E        - Cambiar escena\n");
    printf("=============================================\n");
}

void limpiar() {
    GLuint texturas[] = {texturaPiso, texturaParedLab,texturaBanqueta, texturaDispensador, texturaExamen, texturaPasto};
    int numTexturas = sizeof(texturas) / sizeof(texturas[0]);
    
    for (int i = 0; i < numTexturas; i++) {
        if (texturas[i] != 0) {
            glDeleteTextures(1, &texturas[i]);
        }
    }
    
    printf("Texturas liberadas\n");

    //liberar memoria del timeline
    printf("\n Liberando memoria del timeline...\n");
    liberarTimeline(eventoInicio);
    eventoInicio = NULL;
    eventoActual = NULL;
    printf("Memoria del timeline liberada.\n");
}

/* ============================================================================
 * main
 * ============================================================================ */

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(ANCHO_VENTANA, ALTO_VENTANA);
    glutInitWindowPosition(50, 50);
    
    // crear ventana principal
    ventanaPrincipal = glutCreateWindow("Plankton: El Robo de la Formula Recursiva");
    
    inicializar();
    
    glutDisplayFunc(mostrar);
    glutReshapeFunc(redimensionar);
    glutKeyboardFunc(teclado);
    glutSpecialFunc(teclasEspeciales);
    
    // crear subventana del menú
    subventanaMenu = glutCreateSubWindow(ventanaPrincipal, 
                                          MENU_X, MENU_Y, 
                                          MENU_ANCHO, MENU_ALTO);
    glutDisplayFunc(mostrarSubventanaMenu);
    glutMouseFunc(clickMenuMouse);
    glutPassiveMotionFunc(movimientoMenuMouse);
    
    // volver a la ventana principal
    glutSetWindow(ventanaPrincipal);
    
    glutTimerFunc(16, actualizar, 0);
    
    atexit(limpiar);
    
    glutMainLoop();
    return 0;
}