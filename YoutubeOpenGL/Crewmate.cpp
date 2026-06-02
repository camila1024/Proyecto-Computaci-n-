#include "Crewmate.h"

#ifdef _WIN32
#include <windows.h>
#endif

#include <GL/gl.h>

// CONSTRUCTOR: Inicializa las variables
Crewmate::Crewmate()
    : pos_x(0.0f),
    pos_y(0.0f),
    pos_z(0.0f),
    rotation(0.0f) {
}

void Crewmate::setPosition(float x, float y, float z) {
    pos_x = x;
    pos_y = y;
    pos_z = z;
}

void Crewmate::setRotation(float angle) {
    rotation = angle;
}

// RENDERBLOCK: El prefijo Crewmate:: es VITAL aquí para evitar el error LNK2019
void Crewmate::renderBlock(float width, float height, float depth) {
    float w = width / 2.0f;
    float h = height / 2.0f;
    float d = depth / 2.0f;

    glBegin(GL_QUADS);
    // FRONT
    glVertex3f(-w, -h, d); glVertex3f(w, -h, d); glVertex3f(w, h, d); glVertex3f(-w, h, d);
    // BACK
    glVertex3f(-w, -h, -d); glVertex3f(-w, h, -d); glVertex3f(w, h, -d); glVertex3f(w, -h, -d);
    // LEFT
    glVertex3f(-w, -h, -d); glVertex3f(-w, -h, d); glVertex3f(-w, h, d); glVertex3f(-w, h, -d);
    // RIGHT
    glVertex3f(w, -h, -d); glVertex3f(w, h, -d); glVertex3f(w, h, d); glVertex3f(w, -h, d);
    // TOP
    glVertex3f(-w, h, -d); glVertex3f(-w, h, d); glVertex3f(w, h, d); glVertex3f(w, h, -d);
    // BOTTOM
    glVertex3f(-w, -h, -d); glVertex3f(w, -h, -d); glVertex3f(w, -h, d); glVertex3f(-w, -h, d);
    glEnd();
}

void Crewmate::draw() {
    glPushMatrix();

    // 1. Transformaciones globales
    glTranslatef(pos_x, pos_y, pos_z);
    glRotatef(rotation, 0.0f, 1.0f, 0.0f);
    glRotatef(-90.0f, 0.0f, 1.0f, 0.0f);

    // 2. ESCALA (Lo hacemos 1.5 veces más grande)
    glScalef(1.5f, 1.5f, 1.5f);

    // =====================================
    // CUERPO
    // =====================================
    glColor3f(0.9f, 0.1f, 0.1f);
    glPushMatrix();
    renderBlock(2.0f, 3.0f, 1.5f);
    glPopMatrix();

    // =====================================
    // MOCHILA
    // =====================================
    glColor3f(0.7f, 0.0f, 0.0f);
    glPushMatrix();
    glTranslatef(-1.1f, 0.3f, 0.0f);
    renderBlock(0.7f, 1.5f, 1.0f);
    glPopMatrix();

    // =====================================
    // VISOR
    // =====================================
    glColor3f(0.5f, 0.9f, 1.0f);
    glPushMatrix();
    glTranslatef(0.7f, 0.5f, 0.0f);
    renderBlock(0.9f, 0.8f, 1.1f);
    glPopMatrix();

    // =====================================
    // PIERNAS (Corregidas para estar una al lado de la otra)
    // =====================================
    glColor3f(0.8f, 0.0f, 0.0f);

    // Pierna Izquierda (Desplazada en Z negativo)
    glPushMatrix();
    glTranslatef(0.0f, -2.0f, -0.45f);
    renderBlock(0.6f, 1.0f, 0.6f);
    glPopMatrix();

    // Pierna Derecha (Desplazada en Z positivo)
    glPushMatrix();
    glTranslatef(0.0f, -2.0f, 0.45f);
    renderBlock(0.6f, 1.0f, 0.6f);
    glPopMatrix();

    glPopMatrix();
}