#ifndef __IGVINTERFAZ
#define __IGVINTERFAZ

#if defined(__APPLE__) && defined(__MACH__)
#include <GLUT/glut.h>
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>
#else

#include <GL/glut.h>

#endif   // defined(__APPLE__) && defined(__MACH__)

#include <string>
#include "igvEscena3D.h"
#include "igvCamara.h"

// Enumeración para controlar qué luz se está moviendo
enum TipoLuzMoviendo {
    LUZ_NINGUNA = 0,
    LUZ_PUNTUAL = 1,
    LUZ_CONO = 2
};

/**
 * Clase para gestionar la interfaz de la aplicación
 */
class igvInterfaz {
private:
    // Atributos

    igvEscena3D escena;   ///< Escena que se visualiza en la interfaz
    igvCamara camara;   ///< Cámara que se utiliza para visualizar la escena

    int ancho_ventana = 0;   ///< Ancho de la ventana de visualización
    int alto_ventana = 0;   ///< Alto de la ventana de visualización

    TipoLuzMoviendo luz_moviendo = LUZ_NINGUNA;   ///< Qué luz se está moviendo actualmente

    static igvInterfaz *_instancia;   ///< Puntero a la instancia de la interfaz (patrón Singleton)

    // Métodos privados

    /// Constructor por defecto (patrón Singleton)
    igvInterfaz() = default;

    void crear_mundo();

public:

    // Métodos públicos

    static igvInterfaz &getInstancia();

    void configura_entorno(int argc, char **argv, int _ancho_ventana, int _alto_ventana, int _pos_X, int _pos_Y,
                           std::string _titulo);

    void inicia_bucle_visualizacion();

    static void reshapeFunc(int w, int h);

    static void displayFunc();

    static void keyboardFunc(unsigned char key, int x, int y);

    static void specialFunc(int key, int x, int y);

    static void menuMateriales(int opcion);

    static void menuTexturas(int opcion);

    static void menuLuces(int opcion);

    static void menuMoverLuces(int opcion);

    static void menuPrincipal(int opcion);

    void inicializa_callbacks();

    int get_ancho_ventana();

    int get_alto_ventana();

    void set_ancho_ventana(int _ancho_ventana);

    void set_alto_ventana(int _alto_ventana);

    TipoLuzMoviendo get_luz_moviendo() { return luz_moviendo; }

    void set_luz_moviendo(TipoLuzMoviendo tipo) { luz_moviendo = tipo; }
};

#endif   // __IGVINTERFAZ