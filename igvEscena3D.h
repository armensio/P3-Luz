#ifndef __IGVESCENA3D
#define __IGVESCENA3D

#if defined(__APPLE__) && defined(__MACH__)
#include <GLUT/glut.h>
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>
#else

#include <GL/glut.h>

#endif // defined(__APPLE__) && defined(__MACH__)

#include "igvFuenteLuz.h"
#include "igvMaterial.h"
#include "igvTextura.h"

/**
 * Los objetos de esta clase representan escenas 3D para su visualización
 */
class igvEscena3D {
private:
    // Atributos

    bool ejes = true;   ///< Indica si hay que dibujar los ejes coordenados o no

    // Luces de la escena
    igvFuenteLuz *luzPuntual;      ///< Luz posicional/puntual
    igvFuenteLuz *luzDireccional;  ///< Luz direccional
    igvFuenteLuz *luzCono;         ///< Cono de luz (spotlight)

    // Array de materiales predefinidos
    igvMaterial *materiales[3];
    int material_activo;

    // Array de texturas
    igvTextura *texturas[3];
    int textura_activa;

public:

    // Constructores por defecto y destructor
    igvEscena3D();

    ~igvEscena3D();

    // Métodos
    // método con las llamadas OpenGL para visualizar la escena
    void visualizar();

    bool get_ejes();

    void set_ejes(bool _ejes);

    igvMaterial *getMaterial() { return materiales[material_activo]; };

    void setMaterialActivo(int indice);

    void setTexturaActiva(int indice);

    // Métodos para control de luces
    igvFuenteLuz *getLuzPuntual() { return luzPuntual; }
    igvFuenteLuz *getLuzDireccional() { return luzDireccional; }
    igvFuenteLuz *getLuzCono() { return luzCono; }

    void activarLuzPuntual(bool activar);
    void activarLuzDireccional(bool activar);
    void activarLuzCono(bool activar);

    bool estaEncendidaLuzPuntual() { return luzPuntual->esta_encendida(); }
    bool estaEncendidaLuzDireccional() { return luzDireccional->esta_encendida(); }
    bool estaEncendidaLuzCono() { return luzCono->esta_encendida(); }

private:
    void pintar_ejes();

    void pintar_quad();

    void pintar_quad(float div_x, float div_z);
};

#endif   // __IGVESCENA3D