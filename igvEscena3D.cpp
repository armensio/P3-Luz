#include <cstdlib>
#include <stdio.h>

#include "igvEscena3D.h"


igvEscena3D::igvEscena3D() {
    ejes = true;

    // Configurar luz ambiente global
    GLfloat luzAmbienteGlobal[] = {0.3, 0.3, 0.3, 1.0};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, luzAmbienteGlobal);

    // Luz puntual (posicional) - situada arriba y al centro
    luzPuntual = new igvFuenteLuz(
            GL_LIGHT0,
            igvPunto3D(1, 1, 1),   // Posición centrada sobre la escena
            igvColor(0, 0, 0, 1),  // Ambiente tenue
            igvColor(1, 1, 1, 1),  // Difuso blanco intenso
            igvColor(1, 1, 1, 1),  // Especular blanco
            1, 0, 0                // Atenuación suave
    );
    luzPuntual->encender();

    // Luz direccional - como el sol, desde arriba y ligeramente lateral
    luzDireccional = new igvFuenteLuz(
            GL_LIGHT1,
            igvPunto3D(-1, 1, -1),       // Dirección (se normalizará)
            igvColor(1, 1, 1, 1),  // Ambiente muy tenue
            igvColor(0.6, 0.6, 0.5, 1),  // Difuso amarillento (sol)
            igvColor(0.3, 0.3, 0.3, 1),  // Especular suave
            0, 0, 0                       // Sin atenuación (luz direccional)
    );
    luzDireccional->encender();

    // Cono de luz (spotlight) - apuntando al centro del suelo
    luzCono = new igvFuenteLuz(
            GL_LIGHT2,
            igvPunto3D(5, 2.5, 2),       // Posición lateral elevada
            igvColor(0, 0, 0, 1),        // Sin ambiente
            igvColor(1, 1, 1, 1),  // Difuso cálido intenso
            igvColor(1, 1, 1, 1),  // Especular blanco intenso
            1, 0, 0,               // Atenuación
            igvPunto3D(-1, -1, 0),       // Dirección hacia el centro
            30,                          // Ángulo de apertura del cono
            0                           // Exponente de concentración
    );
    luzCono->encender();

    // Inicializar 3 materiales diferentes
    // Material 0: Rojo oscuro (original)
    materiales[0] = new igvMaterial(
            igvColor(0.15, 0, 0),
            igvColor(0.5, 0, 0),
            igvColor(0.5, 0, 0),
            120
    );

    // Material 1: Azul brillante
    materiales[1] = new igvMaterial(
            igvColor(0, 0, 0.15),
            igvColor(0, 0, 0.7),
            igvColor(0.8, 0.8, 0.8),
            100
    );

    // Material 2: Verde metálico
    materiales[2] = new igvMaterial(
            igvColor(0, 0.15, 0),
            igvColor(0, 0.6, 0),
            igvColor(0.9, 0.9, 0.9),
            80
    );

    material_activo = 0;

    // Inicializar array de texturas (se cargarán bajo demanda)
    texturas[0] = nullptr;
    texturas[1] = nullptr;
    texturas[2] = nullptr;
    textura_activa = 0;
}

igvEscena3D::~igvEscena3D() {
    delete luzPuntual;
    delete luzDireccional;
    delete luzCono;

    for (int i = 0; i < 3; i++) {
        delete materiales[i];
        delete texturas[i];
    }
}

/**
 * Método para pintar los ejes coordenados llamando a funciones de OpenGL
 */
void igvEscena3D::pintar_ejes() {
    GLfloat rojo[] = {1, 0, 0, 1.0};
    GLfloat verde[] = {0, 1, 0, 1.0};
    GLfloat azul[] = {0, 0, 1, 1.0};

    glMaterialfv(GL_FRONT, GL_EMISSION, rojo);
    glBegin(GL_LINES);
    glVertex3f(1000, 0, 0);
    glVertex3f(-1000, 0, 0);
    glEnd();

    glMaterialfv(GL_FRONT, GL_EMISSION, verde);
    glBegin(GL_LINES);
    glVertex3f(0, 1000, 0);
    glVertex3f(0, -1000, 0);
    glEnd();

    glMaterialfv(GL_FRONT, GL_EMISSION, azul);
    glBegin(GL_LINES);
    glVertex3f(0, 0, 1000);
    glVertex3f(0, 0, -1000);
    glEnd();
}

/**
 * Método para pintar un cuadrilátero en la escena
 */
void igvEscena3D::pintar_quad() {
    float ini_x = 0.0;
    float ini_z = 0.0;
    float tam_x = 5.0;
    float tam_z = 5.0;

    glNormal3f(0, 1, 0);
    glBegin(GL_QUADS);
    glVertex3f(ini_x, 0.0, ini_z);
    glVertex3f(ini_x, 0.0, ini_z + tam_z);
    glVertex3f(ini_x + tam_x, 0.0, ini_z + tam_z);
    glVertex3f(ini_x + tam_x, 0.0, ini_z);
    glEnd();
}

void igvEscena3D::pintar_quad(float div_x, float div_z) {
    float ini_x = 0.0;
    float ini_z = 0.0;
    float tam_x = 5.0;
    float tam_z = 5.0;

    float longX = tam_x / div_x;
    float longZ = tam_z / div_z;

    glNormal3f(0, 1, 0);
    for (int i = 0; i < div_x; i++) {
        for (int j = 0; j < div_z; j++) {
            glBegin(GL_QUADS);
            glTexCoord2f((ini_x + i * longX) / tam_x, (ini_z + j * longZ) / tam_z);
            glVertex3f(ini_x + i * longX, 0.0f, ini_z + j * longZ);

            glTexCoord2f((ini_x + i * longX) / tam_x, (ini_z + (j + 1) * longZ) / tam_z);
            glVertex3f(ini_x + i * longX, 0.0f, ini_z + (j + 1) * longZ);

            glTexCoord2f((ini_x + (i + 1) * longX) / tam_x, (ini_z + (j + 1) * longZ) / tam_z);
            glVertex3f(ini_x + (i + 1) * longX, 0.0f, ini_z + (j + 1) * longZ);

            glTexCoord2f((ini_x + (i + 1) * longX) / tam_x, (ini_z + j * longZ) / tam_z);
            glVertex3f(ini_x + (i + 1) * longX, 0.0f, ini_z + j * longZ);
            glEnd();
        }
    }
}

// Métodos públicos

/**
 * Método con las llamadas OpenGL para visualizar la escena
 */
void igvEscena3D::visualizar() {  // crear el modelo
    glPushMatrix(); // guarda la matriz de modelado

    if (ejes) {
        pintar_ejes(); // se pintan los ejes
    }

    // Aplicar todas las luces
    luzPuntual->aplicar();
    luzDireccional->aplicar();
    luzCono->aplicar();

    // Aplicar el material activo
    materiales[material_activo]->aplicar();

    // Cargar y aplicar la textura activa
    if(texturas[textura_activa] == nullptr) {
        // Cargar las texturas bajo demanda
        if(textura_activa == 0) {
            texturas[0] = new igvTextura((char *) "../mapa.png");
        } else if(textura_activa == 1) {
            texturas[1] = new igvTextura((char *) "../textura2.png");
        } else if(textura_activa == 2) {
            texturas[2] = new igvTextura((char *) "../tablero.png");
        }
    }

    if(texturas[textura_activa] != nullptr) {
        texturas[textura_activa]->aplicar();
    }

    pintar_quad(50, 50);

    glPopMatrix(); // restaura la matriz de modelado
}

/**
 * Método para consultar si hay que dibujar los ejes o no
 * @retval true Si hay que dibujar los ejes
 * @retval false Si no hay que dibujar los ejes
 */
bool igvEscena3D::get_ejes() {
    return ejes;
}

/**
 * Método para activar o desactivar el dibujado de los _ejes
 * @param _ejes Indica si hay que dibujar los ejes (true) o no (false)
 * @post El estado del objeto cambia en lo que respecta al dibujado de ejes,
 *       de acuerdo al valor pasado como parámetro
 */
void igvEscena3D::set_ejes(bool _ejes) {
    ejes = _ejes;
}

/**
 * Método para cambiar el material activo
 * @param indice Índice del material (0, 1 o 2)
 */
void igvEscena3D::setMaterialActivo(int indice) {
    if(indice >= 0 && indice < 3) {
        material_activo = indice;
    }
}

/**
 * Método para cambiar la textura activa
 * @param indice Índice de la textura (0, 1 o 2)
 */
void igvEscena3D::setTexturaActiva(int indice) {
    if(indice >= 0 && indice < 3) {
        textura_activa = indice;
    }
}

/**
 * Método para activar/desactivar la luz puntual
 * @param activar true para encender, false para apagar
 */
void igvEscena3D::activarLuzPuntual(bool activar) {
    if(activar) {
        luzPuntual->encender();
    } else {
        luzPuntual->apagar();
    }
}

/**
 * Método para activar/desactivar la luz direccional
 * @param activar true para encender, false para apagar
 */
void igvEscena3D::activarLuzDireccional(bool activar) {
    if(activar) {
        luzDireccional->encender();
    } else {
        luzDireccional->apagar();
    }
}

/**
 * Método para activar/desactivar el cono de luz
 * @param activar true para encender, false para apagar
 */
void igvEscena3D::activarLuzCono(bool activar) {
    if(activar) {
        luzCono->encender();
    } else {
        luzCono->apagar();
    }
}