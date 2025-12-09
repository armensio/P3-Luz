#include <cstdlib>
#include <stdio.h>

#include "igvEscena3D.h"


igvEscena3D::igvEscena3D() {
    ejes = true;
    bombilla = new igvFuenteLuz(
            GL_LIGHT0,
            igvPunto3D(1, 1, 1),
            igvColor(0, 0, 0, 1),
            igvColor(1, 1, 1, 1),
            igvColor(1, 1, 1, 1),
            1, 0, 0
    );
    bombilla->encender();

    foco = new igvFuenteLuz(
            GL_LIGHT1,
            igvPunto3D(3, 1, 1),
            igvColor(0, 0, 0, 1),
            igvColor(1, 1, 1, 1),
            igvColor(1, 1, 1, 1),
            1, 0, 0,
            igvPunto3D(0, -1, 0),
            45,
            0
    );
    foco->encender();

    material = new igvMaterial(
            igvColor(0.15, 0, 0),
            igvColor(0.5, 0, 0),
            igvColor(0.5, 0, 0),
            120
    );
    textura = nullptr;
}

igvEscena3D::~igvEscena3D() {
    delete bombilla;
    delete foco;
    delete material;
    delete textura;
}

/**
 * M�todo para pintar los ejes coordenados llamando a funciones de OpenGL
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
 * M�todo para pintar un cuadril�tero en la escena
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

// M�todos p�blicos

/**
 * M�todo con las llamadas OpenGL para visualizar la escena
 */
void igvEscena3D::visualizar() {  // crear el modelo
    glPushMatrix(); // guarda la matriz de modelado

    if (ejes) {
        pintar_ejes(); // se pintan los ejes
    }

    // luces se aplican antes de las transformaciones a la escena para que permanezcan fijas

    // TODO: APARTADO A: Define y aplica la luz puntual especificada en el gui�n de pr�cticas
    bombilla->aplicar(); //Creo las luces, materiales y textura en el constructor para no generarlas con cada actualización de la ventana

    // TODO: APARTADO E: Define y aplica la luz tipo foco especificada en el gui�n de pr�cticas
    foco->aplicar();

    /* TODO: Apartado B: definir y aplicar las propiedades de material indicadas en el gui�n de pr�cticas */
    material->aplicar();

    /* TODO: Apartado D: sustituir los valores correspondientes a la componente R del coeficiende difuso,
                   la componente R del coeficiente especular y el exponente de Phong, por el valor
                          del atributo correspondiente de la clase igvEscena */
    //Teclas

    /* TODO: Apartado F: A�ade aqu� la creaci�n del objeto textura y su aplicaci�n */
    if(textura==nullptr){
        textura = new igvTextura((char *) "../mapa.png"); //Solo la cargo la 1 vez
    }
    textura->aplicar();
    pintar_quad(50, 50);

    //pintar_quad ();

    glPopMatrix(); // restaura la matriz de modelado
}

/**
 * M�todo para consultar si hay que dibujar los ejes o no
 * @retval true Si hay que dibujar los ejes
 * @retval false Si no hay que dibujar los ejes
 */
bool igvEscena3D::get_ejes() {
    return ejes;
}

/**
 * M�todo para activar o desactivar el dibujado de los _ejes
 * @param _ejes Indica si hay que dibujar los ejes (true) o no (false)
 * @post El estado del objeto cambia en lo que respecta al dibujado de ejes,
 *       de acuerdo al valor pasado como par�metro
 */
void igvEscena3D::set_ejes(bool _ejes) {
    ejes = _ejes;
}

