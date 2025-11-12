#include "bits/stdc++.h"
#include <GL/glut.h>

const int drops = 100;
float rainX[drops];
float rainY[drops];
float rainLength[drops];
bool isRaining = false;
bool isNight = false;
bool isLaunch = false;
float rocketY = 0.0f;
float cloudX1 = 0.0f;
float cloudX2 = 0.0f;
float bladeAngle = 0.0f;
float carX1 = 0.0f;
float carX2 = 0.0f;
float wheelAngle = 0.0f;
float shipX = 0.0f;
bool shipDrt = 0;

void circle(float cx, float cy, float r) {
    glBegin(GL_POLYGON);
    for (int i = 0; i < 360; i++) {
        float theta = i * 3.1416f / 180.0f;
        float x = r * cos(theta);
        float y = r * sin(theta);
        glVertex2f(cx + x, cy + y);
    }
    glEnd();
}

void initializeRain() {             // =============  rain  =================
    for(int i = 0; i < drops; i++) {
        rainX[i] = rand() % 22;
        rainY[i] = rand() % 12;
        rainLength[i] = 0.1 + (rand() % 10) / 20.0;
        rainLength[i] = 0.1 + (rand() % 4) / 10.0;
    }
}

void rain() {
    if (!isRaining) return;
    initializeRain();
    glColor3f(0.5, 0.5, 1.0);
    glBegin(GL_LINES);
    for (int i = 0; i < drops; ++i) {
        glVertex2f(rainX[i], rainY[i]);
        glVertex2f(rainX[i], rainY[i] - rainLength[i]);
    }
    glEnd();
}


void sky(){                        // -=============   Background sky ===============
    glBegin(GL_QUADS);
    if(isNight){
        glColor3f(0.0, 0.0, 0.0);
        glVertex2f(0.0f, 10.0f);
        glVertex2f(20.0f, 10.0f);

        glColor3f(0.5, 0.5, 0.5);
        glVertex2f(20.0f, 4.0f);
        glVertex2f(0.0f, 4.0f);
        glEnd();
    }
    else{
        glColor3f(0.0, 0.0, 0.9);
        glVertex2f(0.0f, 10.0f);
        glVertex2f(20.0f, 10.0f);

        glColor3f(1, 0.996078, 0.796078);
        glVertex2f(20.0f, 2.0f);
        glVertex2f(0.0f, 2.0f);
        glEnd();

        glColor3f(0.8f, 0.8f, 0.0f);
        circle(17.0f, 8.3f, 0.7f);
    }
}

void cloud1(){              // ===========  cloud01  =============
    glPushMatrix();
    glTranslatef(cloudX1, 0.0f, 0.0f);

    glColor3f(0.972549, 0.980392, 0.988235);
    circle(0.0f, 8.0f, 0.3f);
    circle(0.3f, 8.1f, 0.3f);
    circle(0.3f, 7.9f, 0.3f);
    circle(0.6f, 8.0f, 0.3f);

    glPopMatrix();
}

void cloud2(){  // cloud02
    glPushMatrix();
    glTranslatef(cloudX2, 0.0f, 0.0f);

    glColor3f(0.973, 0.983, 0.987);
    circle(0.0f, 8.0f, 0.3f);
    circle(0.3f, 7.9f, 0.3f);
    circle(0.6f, 7.9f, 0.3f);
    circle(0.9f, 8.0f, 0.3f);
    circle(0.5f, 8.1f, 0.4f);

    glPopMatrix();
}

void cloud3(){
    glPushMatrix();
    glTranslatef(cloudX2+7.0f, 0.0f, 0.0f);

    glColor3f(0.973, 0.983, 0.987);
    circle(0.0f, 8.0f, 0.3f);
    circle(0.3f, 7.9f, 0.3f);
    circle(0.6f, 7.9f, 0.3f);
    circle(0.9f, 8.0f, 0.3f);
    circle(1.2f, 8.0f, 0.3f);
    circle(0.5f, 8.1f, 0.4f);

    glPopMatrix();
}

void ground() {             // ==========  ground  ============
    glBegin(GL_QUADS);
    glColor3f(0.56, 0.81, 0.3);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(0.0f, 4.0f);
    glVertex2f(20.0f, 4.0f);
    glVertex2f(20.0f, 0.0f);
    glEnd();
}

void river() {                // ===========  river  ===========
    glBegin(GL_POLYGON);
    glColor3f(0.298, 0.8, 1.0);
    glVertex2f(0.0f, 1.5f);
    glVertex2f(2.0f, 2.5f);
    glVertex2f(3.0f, 4.0f);
    glVertex2f(3.0f, 4.0f);
    glVertex2f(0.0f, 4.0f);
    glVertex2f(0.0f, 1.5f);
    glEnd();
}

void tree(float x, float y){         // =============  tree   ===========
    glBegin(GL_QUADS);
    glColor3f(0.458824, 0.305882, 0.101961);
    glVertex2f(x, y);
    glVertex2f(x+0.2f, y);
    glVertex2f(x+0.2f, y+0.4f);
    glVertex2f(x, y+0.4f);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3f(0.278431, 0.4, 0.231373);
    glVertex2f(x-0.2f, y+0.25f);
    glVertex2f(x+0.1f, y+0.65f);
    glVertex2f(x+0.4f, y+0.25f);
    glEnd();
    glBegin(GL_TRIANGLES);
    glColor3f(0.36, 0.70, 0.21);
    glVertex2f(x-0.2f, y+0.4f);
    glVertex2f(x+0.1f, y+0.8f);
    glVertex2f(x+0.4f, y+0.4f);
    glEnd();
    glBegin(GL_TRIANGLES);
    glColor3f(0.521569, 0.662745, 0.278431);
    glVertex2f(x-0.2f, y+0.55f);
    glVertex2f(x+0.1f, y+0.95f);
    glVertex2f(x+0.4f, y+0.55f);
    glEnd();
}

void roadLine(float x){
    glLineWidth(1.0);
    glBegin(GL_LINE_STRIP);
    glColor3f(1.0, 1.0, 1.0);
    glVertex2f(x, 0.6f);
    glVertex2f(x+0.8, 0.6f);
    glEnd();
}
void road(){
    glBegin(GL_QUADS);
    glColor3f(0.2, 0.2, 0.2);
    glVertex2f(0.0f, 0.2f);
    glVertex2f(0.0f, 1.0f);
    glVertex2f(20.0f, 1.0f);
    glVertex2f(20.0f, 0.2f);
    glEnd();
    roadLine(0.4);
    roadLine(2.0);
    roadLine(3.6);
    roadLine(5.2);
    roadLine(6.8);
    roadLine(8.4);
    roadLine(10.0);
    roadLine(11.6);
    roadLine(13.2);
    roadLine(14.8);
    roadLine(16.4);
    roadLine(18.0);
    roadLine(19.6);
}

void mountain(){                  // ===================  mountains  =================
    glBegin(GL_POLYGON);
    glColor3f(0.36, 0.70, 0.21);
    glVertex2f(3.0, 4.0);
    glVertex2f(4.0, 5.0);
    glVertex2f(5.0, 4.0);
    glVertex2f(3.7, 3.8);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3f(0.24, 0.48, 0.15);
    glVertex2f(3.0, 4.0);
    glVertex2f(4.0, 5.0);
    glVertex2f(3.7, 3.8);
    glEnd();
}
void mountain1(){
    glBegin(GL_POLYGON);
    glColor3f(0.36, 0.70, 0.21);
    glVertex2f(4.0, 4.0);
    glVertex2f(6.0, 5.8);
    glVertex2f(8.0, 4.0);
    glVertex2f(5.5, 3.6);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3f(0.24, 0.48, 0.15);
    glVertex2f(4.0, 4.0);
    glVertex2f(6.0, 5.8);
    glVertex2f(5.8, 5.0);
    glVertex2f(6.2, 4.6);
    glVertex2f(5.5, 3.6);
    glVertex2f(4.0, 4.0);
    glEnd();
}
void mountain2(){
    glBegin(GL_POLYGON);
    glColor3f(0.36, 0.70, 0.21);
    glVertex2f(7.0, 4.0);
    glVertex2f(9.0, 6.2);
    glVertex2f(9.4, 6.0);
    glVertex2f(10.0, 6.8);
    glVertex2f(10.8, 6.0);
    glVertex2f(11.0, 6.2);
    glVertex2f(13.0, 4.0);
    glVertex2f(9.7, 3.4);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3f(0.24, 0.48, 0.15);
    glVertex2f(7.0, 4.0);
    glVertex2f(9.0, 6.2);
    glVertex2f(9.4, 6.0);
    glVertex2f(10.0, 6.8);
    glVertex2f(9.7, 5.8);
    glVertex2f(10.2, 5.6);
    glVertex2f(9.8, 4.6);
    glVertex2f(10.4, 4.4);
    glVertex2f(9.7, 3.4);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3f(0.9, 0.9, 0.9);
    glVertex2f(8.62, 5.8);
    glVertex2f(9.0, 6.2);
    glVertex2f(9.4, 6.0);
    glVertex2f(10.0, 6.8);
    glVertex2f(10.8, 6.0);
    glVertex2f(11.0, 6.2);
    glVertex2f(11.38, 5.8);
    glVertex2f(10.4, 5.6);
    glVertex2f(10.0, 5.8);
    glVertex2f(9.4, 5.6);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3f(0.7, 0.7, 0.7);
    glVertex2f(10.0, 6.8);
    glVertex2f(9.1, 5.9);
    glVertex2f(9.3, 5.8);
    glVertex2f(9.6, 6.1);
    glVertex2f(9.8, 5.8);
    glEnd();
}
void mountain3() {
    glBegin(GL_POLYGON);
    glColor3f(0.36, 0.70, 0.21);
    glVertex2f(14.0, 6.0);
    glVertex2f(12.0, 4.0);
    glVertex2f(13.8, 3.5);
    glVertex2f(16.0, 4.0);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3f(0.24, 0.48, 0.15);
    glVertex2f(14.0, 6.0);
    glVertex2f(12.0, 4.0);
    glVertex2f(13.8, 3.5);
    glVertex2f(14.0, 4.5);
    glEnd();
}
void mountain4() {
    glBegin(GL_POLYGON);
    glColor3f(0.36, 0.70, 0.21);
    glVertex2f(15.0, 4.0);
    glVertex2f(18.0, 6.3);
    glVertex2f(21.0, 4.0);
    glVertex2f(17.4, 3.4);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3f(0.24, 0.48, 0.15);
    glVertex2f(15.0, 4.0);
    glVertex2f(18.0, 6.3);
    glVertex2f(18.2, 6.14);
    glVertex2f(17.8, 5.5);
    glVertex2f(18.2, 5.0);
    glVertex2f(17.4, 3.4);
    glEnd();
}
void mountain5(){
    glBegin(GL_POLYGON);
    glColor3f(0.31, 0.55, 0.30);
    glVertex2f(3.0, 4.0);
    glVertex2f(7.8, 6.8);
    glVertex2f(13.0, 4.0);
    glEnd();
}
void mountain6(){
    glBegin(GL_POLYGON);
    glColor3f(0.31, 0.55, 0.30);
    glVertex2f(8.0, 4.0);
    glVertex2f(15.0, 6.5);
    glVertex2f(20.0, 4.0);
    glEnd();
}

void window(float xa, float ya, float xb, float yb){  // ==========  window ==========
    glBegin(GL_QUADS);
    glColor3f(0.44, 0.66, 0.89);
    glVertex2f(xa, ya);
    glVertex2f(xb, ya);
    glColor3f(0.34, 0.56, 0.79);
    glVertex2f(xb, yb);
    glVertex2f(xa, yb);
    glEnd();
}

void building(){            //  ============== building  ==============

    glBegin(GL_POLYGON);
    glColor3f(0.4, 0.4, 0.4);
    glVertex2f(10.3, 1.2);
    glVertex2f(10.3, 2.5);
    glVertex2f(20.0, 2.5);
    glVertex2f(20.0, 1.2);
    glEnd();
    // b1
    glColor3f(0.93, 0.95, 0.91);
    glBegin(GL_POLYGON);
    glVertex2f(20.0, 1.5);
    glVertex2f(20.0, 5.0);
    glVertex2f(19.5, 5.0);
    glVertex2f(19.0, 4.5);
    glVertex2f(18.5, 4.5);
    glVertex2f(18.0, 4.0);
    glVertex2f(18.0, 1.5);
    glEnd();
    window(18.1, 1.7, 19.9, 2.0);
    window(18.1, 2.2, 19.9, 2.5);
    window(18.1, 2.7, 19.9, 3.0);
    window(18.1, 3.2, 19.9, 3.5);
    window(18.1, 3.7, 19.9, 4.0);
    window(18.5, 4.15, 19.9, 4.35);
    window(19.4, 4.6, 19.9, 4.8);

    // b2
    glColor3f(0.8, 0.8, 0.8);
    glBegin(GL_POLYGON);
    glVertex2f(18.0, 1.5);
    glVertex2f(18.0, 5.0);
    glVertex2f(17.0, 5.0);
    glVertex2f(16.5, 4.5);
    glVertex2f(16.0, 4.5);
    glVertex2f(16.0, 1.5);
    glEnd();
    window(16.7, 1.7, 17.9, 2.0);
    window(16.7, 2.2, 17.9, 2.5);
    window(16.7, 2.7, 17.9, 3.0);
    window(16.7, 3.2, 17.9, 3.5);
    window(16.7, 3.7, 17.9, 4.0);
    window(16.7, 4.15, 17.9, 4.4);
    window(17.0, 4.6, 17.9, 4.9);
    window(16.1, 1.7, 16.6, 4.4);

    // b3
    glColor3f(0.93, 0.95, 0.91);
    glBegin(GL_POLYGON);
    glVertex2f(16.0, 1.8);
    glVertex2f(16.0, 4.0);
    glVertex2f(14.0, 4.0);
    glVertex2f(14.0, 1.8);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(15.7, 4.0);
    glVertex2f(15.7, 4.3);
    glVertex2f(14.8, 4.3);
    glVertex2f(14.8, 4.0);
    glEnd();
    window(14.1, 2.0, 14.4, 2.3);
    window(14.6, 2.0, 14.9, 2.3);
    window(15.1, 2.0, 15.4, 2.3);
    window(15.6, 2.0, 15.9, 2.3);

    window(14.1, 2.5, 14.4, 2.8);
    window(14.6, 2.5, 14.9, 2.8);
    window(15.1, 2.5, 15.4, 2.8);
    window(15.6, 2.5, 15.9, 2.8);

    window(14.1, 3.0, 14.4, 3.3);
    window(14.6, 3.0, 14.9, 3.3);
    window(15.1, 3.0, 15.4, 3.3);
    window(15.6, 3.0, 15.9, 3.3);

    window(14.1, 3.5, 14.4, 3.8);
    window(14.6, 3.5, 14.9, 3.8);
    window(15.1, 3.5, 15.4, 3.8);
    window(15.6, 3.5, 15.9, 3.8);

    // b5
    glColor3f(0.93, 0.95, 0.91);
    glBegin(GL_POLYGON);
    glVertex2f(12.0, 1.8);
    glVertex2f(12.0, 4.8);
    glVertex2f(10.5, 5.3);
    glVertex2f(10.5, 1.8);
    glEnd();
    window(10.6, 2.0, 11.9, 2.2);
    window(10.6, 2.3, 11.9, 2.5);
    window(10.6, 2.6, 11.9, 2.8);
    window(10.6, 2.9, 11.9, 3.1);
    window(10.6, 3.2, 11.9, 3.4);
    window(10.6, 3.5, 11.9, 3.7);
    window(10.6, 3.8, 11.9, 4.0);
    window(10.6, 4.1, 11.9, 4.3);
    window(10.6, 4.4, 11.9, 4.6);

    // b4
    glColor3f(0.737255, 0.8, 0.862745);
    glBegin(GL_POLYGON);
    glVertex2f(14.0, 1.5);
    glVertex2f(14.0, 4.2);
    glVertex2f(12.0, 4.2);
    glVertex2f(11.5, 2.5);
    glVertex2f(11.5, 1.5);
    glEnd();
    window(13.6, 1.7, 13.9, 4.0);
    window(13.2, 1.7, 13.5, 4.0);
    window(11.6, 1.7, 13.1, 2.0);
    window(11.6, 2.1, 13.1, 2.4);
    window(11.7, 2.5, 13.1, 2.8);
    window(11.8, 2.9, 13.1, 3.2);
    window(11.9, 3.3, 13.1, 3.6);
    window(12.0, 3.7, 13.1, 4.0);
}

void rocket(){                 // ===============  rocket01  ================
    glPushMatrix();
    glTranslatef(0.0f, rocketY, 0.0f);

    glBegin(GL_QUADS);   // wing
    glColor3f(0.745098, 0.192157, 0.266667);
    glVertex2f(3.1, 1.5);
    glVertex2f(3.6, 1.5);
    glVertex2f(3.6, 3.0);
    glVertex2f(3.1, 2.0);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2f(4.5, 4.0);
    glVertex2f(4.7, 3.7);
    glVertex2f(4.5, 3.65);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2f(3.5, 4.0);
    glVertex2f(3.3, 3.7);
    glVertex2f(3.5, 3.65);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(4.4, 1.5);
    glVertex2f(4.9, 1.5);
    glVertex2f(4.9, 2.0);
    glVertex2f(4.4, 3.0);
    glEnd();

    glBegin(GL_QUADS);    // body
    glColor3f(0.85098, 0.917647, 0.992157);
    glVertex2f(3.6, 1.5);
    glVertex2f(4.4, 1.5);
    glVertex2f(4.5, 4.0);
    glVertex2f(3.5, 4.0);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(3.5, 4.0);
    glVertex2f(3.6, 4.25);
    glVertex2f(4.0, 4.5);
    glVertex2f(4.4, 4.25);
    glVertex2f(4.5, 4.0);
    glEnd();
    window(3.65, 3.9, 3.75, 4.0);
    window(3.85, 3.9, 3.95, 4.0);
    window(4.05, 3.9, 4.15, 4.0);
    window(4.25, 3.9, 4.35, 4.0);

    window(3.75, 4.1, 3.85, 4.2);
    window(3.95, 4.1, 4.05, 4.2);
    window(4.15, 4.1, 4.25, 4.2);


    glBegin(GL_POLYGON);
    glColor3f(0.737255, 0.8, 0.862745);
    glVertex2f(3.59, 2.0);
    glVertex2f(4.41, 2.0);
    glVertex2f(4.45, 2.5);
    glVertex2f(3.55, 2.5);
    glEnd();
    glLineWidth(1.0);
    glBegin(GL_LINE_STRIP);
    glColor3f(0.6, 0.6, 0.6);
    glVertex2f(3.59, 2.0);
    glVertex2f(4.41, 2.0);
    glVertex2f(4.45, 2.5);
    glVertex2f(3.55, 2.5);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.737255, 0.8, 0.862745);
    glVertex2f(3.54, 2.8);
    glVertex2f(4.45, 2.8);
    glVertex2f(4.47, 2.9);
    glVertex2f(3.53, 2.9);
    glEnd();
    glLineWidth(1.0);
    glBegin(GL_LINE_STRIP);
    glColor3f(0.6, 0.6, 0.6);
    glVertex2f(3.54, 2.8);
    glVertex2f(4.45, 2.8);
    glVertex2f(4.47, 2.9);
    glVertex2f(3.53, 2.9);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.603922, 0.65098, 0.698039);
    glVertex2f(3.6, 1.5);
    glVertex2f(4.4, 1.5);
    glVertex2f(4.42, 1.7);
    glVertex2f(3.58, 1.7);
    glEnd();
    glLineWidth(1.0);
    glBegin(GL_LINE_STRIP);
    glColor3f(0.5, 0.5, 0.5);
    glVertex2f(3.6, 1.5);
    glVertex2f(4.4, 1.5);
    glVertex2f(4.42, 1.7);
    glVertex2f(3.58, 1.7);
    glVertex2f(3.59, 1.6);
    glVertex2f(4.42, 1.6);
    glEnd();

    glColor3f(0.4, 0.4, 0.4);
    circle(4.0f, 3.5f, 0.17f);
    glColor3f(0.44, 0.66, 0.89);
    circle(4.0f, 3.5f, 0.14f);

    if(rocketY != 0){        // boster
    glBegin(GL_POLYGON);
    glColor3f(0.941176, 0.576471, 0.0980392);
    glVertex2f(3.6, 1.5);
    glVertex2f(3.4, 1.3);
    glVertex2f(3.75, 1.4);
    glVertex2f(4.0, 1.2);
    glVertex2f(4.25, 1.4);
    glVertex2f(4.6, 1.3);
    glVertex2f(4.4, 1.5);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3f(0.9, 0.9, 0.0);
    glVertex2f(3.7, 1.5);
    glVertex2f(4.0, 1.35);
    glVertex2f(4.3, 1.5);
    glEnd();
    }

    glPopMatrix();

}

void landingZone(){            // ================ rocket landing zone ================
    glBegin(GL_QUADS);
    glColor3f(0.4, 0.4, 0.4);
    glVertex2f(2.7, 1.5);
    glVertex2f(7.5, 1.5);
    glVertex2f(7.5, 1.25);
    glVertex2f(2.7, 1.25);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.83, 0.85, 0.81);
    glVertex2f(6.0, 1.5);
    glVertex2f(7.3, 1.5);
    glVertex2f(7.3, 3.2);
    glVertex2f(6.0, 3.2);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(5.8, 3.2);
    glVertex2f(7.5, 3.2);
    glVertex2f(7.7, 3.8);
    glVertex2f(5.6, 3.8);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(5.5, 3.8);
    glVertex2f(7.8, 3.8);
    glVertex2f(7.8, 3.9);
    glVertex2f(5.5, 3.9);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.44, 0.66, 0.89);
    glVertex2f(5.9, 3.3);
    glVertex2f(7.4, 3.3);
    glVertex2f(7.6, 3.8);
    glVertex2f(5.7, 3.8);
    glEnd();
    window(6.9, 1.7, 7.2, 3.1);
    window(6.3, 1.5, 6.5, 1.7);
}

void windmill(float x){             // ============  windmill01  ============
    glColor3f(0.65f, 0.65f, 0.65f);

    glBegin(GL_QUADS);
    glVertex2f(6.88f+x, 3.3f);
    glVertex2f(7.12f+x, 3.3f);
    glVertex2f(7.09f+x, 5.3f);
    glVertex2f(6.91f+x, 5.3f);
    glEnd();

    glPushMatrix();
    glTranslatef(7.0f+x, 5.3f, 0.0f);
    glRotatef(bladeAngle, 0.0f, 0.0f, 1.0f);

    glColor3f(0.85f, 0.85f, 0.85f);
    for(int i = 0; i < 3; i++){
        glBegin(GL_TRIANGLES);
        glVertex2f(0.0f, -0.75f);
        glVertex2f(-0.045f, 0.0f);
        glVertex2f(0.045f, 0.0f);
        glEnd();
        glRotatef(120.0f, 0.0f, 0.0f, 1.0f);
    }

    glPopMatrix();

    glColor3f(0.4f, 0.4f, 0.4f);
    circle(7.0f+x, 5.3f, 0.075f);
}

void wheel(float cx, float cy, float r, float angle){   // =========  car  =========
    glColor3f(0.0f, 0.0f, 0.0f);
    circle(cx, cy, r);

    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    for(int i = 0; i < 4; i++){
        float theta = (angle + i * 90) * 3.1416 / 180.0;
        glVertex2f(cx, cy);
        glVertex2f(cx + r * cos(theta), cy + r * sin(theta));
    }
    glEnd();
}

void car1() {   // car01
    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2f(2.0f + carX1, 0.3f);
    glVertex2f(4.5f + carX1, 0.3f);
    glVertex2f(4.5f + carX1, 0.6f);
    glVertex2f(4.3f + carX1, 0.7f);
    glVertex2f(2.0f + carX1, 0.7f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(1.0f, 0.0f, 0.0f);
    glVertex2f(2.0f + carX1, 0.7f);
    glVertex2f(4.0f + carX1, 0.67f);
    glVertex2f(3.5f + carX1, 1.0f);
    glVertex2f(2.5f + carX1, 1.0f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.0f, 0.0f, 1.0f);
    glVertex2f(2.2f + carX1, 0.7f);
    glVertex2f(4.0f + carX1, 0.67f);
    glVertex2f(3.6f + carX1, 0.95f);
    glVertex2f(2.5f + carX1, 0.95f);
    glEnd();

    wheel(2.3f + carX1, 0.4f, 0.15f, wheelAngle);
    wheel(4.0f + carX1, 0.4f, 0.15f, wheelAngle);
}

void car3(){  // car02
    glColor3f(0.7f, 0.7f, 0.7f);
    glBegin(GL_POLYGON);
    glVertex2f(2.0f + carX1-15.0f, 0.3f);
    glVertex2f(4.5f + carX1-15.0f, 0.3f);
    glVertex2f(4.5f + carX1-15.0f, 0.6f);
    glVertex2f(4.3f + carX1-15.0f, 0.7f);
    glVertex2f(2.0f + carX1-15.0f, 0.7f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.7f, 0.7f, 0.7f);
    glVertex2f(2.0f + carX1-15.0f, 0.7f);
    glVertex2f(4.0f + carX1-15.0f, 0.67f);
    glVertex2f(3.5f + carX1-15.0f, 1.0f);
    glVertex2f(2.5f + carX1-15.0f, 1.0f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.0f, 0.0f, 1.0f);
    glVertex2f(2.2f + carX1-15.0f, 0.7f);
    glVertex2f(4.0f + carX1-15.0f, 0.67f);
    glVertex2f(3.6f + carX1-15.0f, 0.95f);
    glVertex2f(2.5f + carX1-15.0f, 0.95f);
    glEnd();

    wheel(2.3f + carX1-15.0f, 0.4f, 0.15f, wheelAngle);
    wheel(4.0f + carX1-15.0f, 0.4f, 0.15f, wheelAngle);
}

void car2() {  // car03
    glColor3f(0.9f, 0.9f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2f(1.9f + carX2, 0.3f+0.4f);
    glVertex2f(4.5f + carX2, 0.3f+0.4f);
    glVertex2f(4.4f + carX2, 0.67f+0.4f);
    glVertex2f(4.3f + carX2, 0.75f+0.4f);
    glVertex2f(4.2f + carX2, 0.7f+0.4f);
    glVertex2f(2.5f + carX2, 0.7f+0.4f);
    glVertex2f(2.18f + carX2, 0.6f+0.4f);
    glVertex2f(2.0f + carX2, 0.5f+0.4f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.9f, 0.9f, 0.0f);
    glVertex2f(3.0f + carX2, 0.7f+0.4f);
    glVertex2f(4.0f + carX2, 0.7f+0.4f);
    glVertex2f(3.5f + carX2, 0.95f+0.4f);
    glVertex2f(3.5f + carX2, 0.95f+0.4f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.0f, 0.0f, 1.0f);
    glVertex2f(2.5f + carX2, 0.65f+0.4f);
    glVertex2f(3.8f + carX2, 0.7f+0.4f);
    glVertex2f(3.6f + carX2, 0.93f+0.4f);
    glVertex2f(3.0f + carX2, 0.95f+0.4f);
    glEnd();

    wheel(2.5f + carX2, 0.4f+0.4f, 0.14f, -wheelAngle);
    wheel(4.0f + carX2, 0.4f+0.4f, 0.14f, -wheelAngle);
}

void ship(float x, float y, float width) {      // ================  ship01  =============
    float height = width * 0.5;
    glPushMatrix();
    glTranslatef(shipX, 0.0f, 0.0f);

    glColor3f(0.5, 0.2, 0.1);
    glBegin(GL_POLYGON);
        glVertex2f(x, y);
        glVertex2f(x + width, y);
        glVertex2f(x + width * 1.1, y + height * 0.3);
        glVertex2f(x - width * 0.1, y + height * 0.3);
    glEnd();

    glColor3f(0.7, 0.7, 0.7);
    glBegin(GL_POLYGON);
        glVertex2f(x + width * 0.2, y + height * 0.3);
        glVertex2f(x + width * 0.8, y + height * 0.3);
        glVertex2f(x + width * 0.75, y + height * 0.6);
        glVertex2f(x + width * 0.25, y + height * 0.6);
    glEnd();

    glColor3f(0.8, 0.0, 0.0);
    glBegin(GL_POLYGON);
        glVertex2f(x + width * 0.45, y + height * 0.6);
        glVertex2f(x + width * 0.55, y + height * 0.6);
        glVertex2f(x + width * 0.55, y + height * 0.9);
        glVertex2f(x + width * 0.45, y + height * 0.9);
    glEnd();

    glPopMatrix();
}

void update(int val){                 // ============  update function  =============

    if(isRaining){
        for(int i = 0; i < drops; ++i){
            rainY[i] -= 0.1f;
            if(rainY[i] < 0.0f){
                rainY[i] = 10.0f;
                rainX[i] = rand() % 20;
                rainLength[i] = 0.2f + (rand() % 5) / 10.0f;
            }
        }
    }
    cloudX1 = (cloudX1 > 21.0f) ? -2.0f : cloudX1 += 0.015f;
    cloudX2 = (cloudX2 < -10.0f) ? 21.0f : cloudX2 -= 0.010f;
    bladeAngle = (bladeAngle >= 360.0f) ? bladeAngle - 360.0f : bladeAngle + 2.0f;

    if(isLaunch) rocketY = (rocketY < 10.0f) ? rocketY += 0.025f : 10.0f;
    else rocketY = (rocketY > 0.0f) ? rocketY -= 0.02f : 0.0f;

    carX1 = (carX1 > 35.0f) ? -7.0f : carX1 += 0.03f;
    carX2 = (carX2 < -5.0f) ? 22.0f : carX2 -= 0.05f;
    wheelAngle = (wheelAngle < -360.0f) ? 360.0f : wheelAngle -= 5.0f;


    if(shipX > 1.20f) shipDrt = 1;
    else if(shipX < -6.0f) shipDrt = 0;
    shipX = (shipDrt == 0) ? shipX += 0.005f : shipX -= 0.005f;

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

void display(){                  // =============  display earth =============
    glClear(GL_COLOR_BUFFER_BIT);
    glClearColor(0.0, 0.0, 0.0, 1.0);

    sky();
    ground();
    river();
    road();

    mountain6();
    mountain5();
    mountain();
    mountain3();
    mountain4();
    mountain2();
    mountain1();

    windmill(0);
    windmill(1.5);
    windmill(3);

    building();
    tree(5, 3.6);
    tree(4.5, 3.65);
    tree(4.1, 3.55);
    tree(3.6, 3.6);
    tree(3.1, 3.55);

    tree(0.1, 1.1);
    tree(1.2, 1.3);
    tree(0.8, 1.2);
    tree(0.5, 1.0);

    tree(19.8, 1.1);
    tree(19.5, 1.0);

    landingZone();
    rocket();

    cloud1();
    cloud2();
    cloud3();

    car2();
    car1();
    car3();

    ship(0, 3, 1);

    rain();

    glutSwapBuffers();
    //glFlush();
}


void keyboard(unsigned char key, int x, int y) {
    if(key == '2' && (rocketY == 0 || rocketY == 10)){
        isRaining = !isRaining;
    }
    if(key == '1' && !isRaining && (rocketY == 0 || rocketY == 10)){
        isLaunch = !isLaunch;
    }
}

void mouse(int button, int state, int x, int y){
    if(button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN){
        isNight = (isNight) ? 0 : 1;
        glutPostRedisplay();
    }
}

int main(int argc, char** argv){
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(1400, 750);
    glutInitWindowPosition(50, 20);
    glutCreateWindow("Scenario 1: Earth");

    gluOrtho2D(0.0, 20.0, 0.0, 10.0);
    glutDisplayFunc(display);
    glutTimerFunc(16, update, 0);

    glutKeyboardFunc(keyboard);
    glutMouseFunc(mouse);
    glutMainLoop();

    return 0;
}
