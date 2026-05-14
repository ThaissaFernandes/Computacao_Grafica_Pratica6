#include <GL/glut.h>
#include <stdlib.h>

float escalaEsquerda = 1.0f;
float moverDireitaY = 0.0f;

void desenhaTriangulo()
{
    glBegin(GL_TRIANGLES);
        glVertex2f(-0.2f, -0.1f);
        glVertex2f( 0.0f,  0.1f);
        glVertex2f( 0.2f, -0.1f);
    glEnd();
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Triângulo esquerdo
    glPushMatrix();
        glTranslatef(-0.5f, 0.0f, 0.0f);
        glScalef(escalaEsquerda, escalaEsquerda, 1.0f);
        glColor3f(1.0f, 0.0f, 0.0f);
        desenhaTriangulo();
    glPopMatrix();

    // Triângulo direito
    glPushMatrix();
        glTranslatef(0.5f, moverDireitaY, 0.0f);
        glColor3f(0.0f, 0.0f, 1.0f);
        desenhaTriangulo();
    glPopMatrix();

    glutSwapBuffers();
}

void keyboard(unsigned char key, int x, int y)
{
    switch(key)
    {
        case 'a':
		case 'A':
    		escalaEsquerda += 0.5f;
    	break;

		case 'd':
		case 'D':
    		escalaEsquerda -= 0.5f;

    		if (escalaEsquerda < 0.5f)
        	escalaEsquerda = 0.5f;

    	break;

        case 'b':
        case 'B':
            moverDireitaY -= 0.2f; // desce
            break;

        case 'c':
        case 'C':
            moverDireitaY += 0.2f; // sobe
            break;

        case 'o':
        case 'O':
            escalaEsquerda = 1.0f;
            moverDireitaY = 0.0f;
            break;

        case 27:
            exit(0);
            break;
    }

    glutPostRedisplay();
}

void init()
{
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    // Define o sistema de coordenadas da tela
    gluOrtho2D(-1.0, 1.0, -1.0, 1.0);

    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);

    glutCreateWindow("Pratica 6 - Dois Triangulos lado a lado");

    init();

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);

    glutMainLoop();

    return 0;
}
