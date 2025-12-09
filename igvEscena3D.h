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
    igvFuenteLuz *bombilla, *foco;
    igvMaterial *material;
    igvTextura *textura;
public:

    // Constructores por defecto y destructor
    igvEscena3D();

    ~igvEscena3D();

    // Métodos
    // método con las llamadas OpenGL para visualizar la escena
    void visualizar();

    bool get_ejes();

    void set_ejes(bool _ejes);

    igvFuenteLuz *getFoco() { return foco; }

    igvMaterial *getMaterial() { return material; };

private:
    void pintar_ejes();

    void pintar_quad();

    void pintar_quad(float div_x, float div_z);
};

#endif   // __IGVESCENA3D
