0// animated_cube_enhanced.cpp
// Enhanced rotating 3D cube with shaders, textures, and special effects
// Compile: g++ animated_cube_enhanced.cpp -o animated_cube_enhanced -lfreeglut -lGL -lGLU
// Run: ./animated_cube_enhanced

#ifdef __APPLE__
#include <GLUT/glut.h>
#include <OpenGL/gl3.h>
#else
#include <GL/freeglut.h>
#include <GL/gl.h>
#include <GL/glu.h>
#endif
#include <cmath>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <vector>

// OpenGL function pointers for shader operations
typedef void (*GLUSEPROGRAMPROC)(GLuint program);
typedef GLuint (*GLCREATESHADERPROC)(GLenum type);
typedef void (*GLSHADERSOURCEPROC)(GLuint shader, GLsizei count, const GLchar* const* string, const GLint* length);
typedef void (*GLCOMPILESHADERPROC)(GLuint shader);
typedef GLuint (*GLCREATEPROGRAMPROC)(void);
typedef void (*GLATTACHSHADERPROC)(GLuint program, GLuint shader);
typedef void (*GLLINKPROGRAMPROC)(GLuint program);
typedef void (*GLUSEPROGRAMPROC)(GLuint program);
typedef void (*GLDELETESHADERPROC)(GLuint shader);
typedef void (*GLDELETEPROGRAMPROC)(GLuint program);
typedef void (*GLGETSHADERIVPROC)(GLuint shader, GLenum pname, GLint* params);
typedef void (*GLGETSHADERINFOLOGPROC)(GLuint shader, GLsizei bufSize, GLsizei* length, GLchar* infoLog);
typedef void (*GLGETPROGRAMIVPROC)(GLuint program, GLenum pname, GLint* params);
typedef void (*GLGETPROGRAMINFOLOGPROC)(GLuint program, GLsizei bufSize, GLsizei* length, GLchar* infoLog);
typedef GLint (*GLGETUNIFORMLOCATIONPROC)(GLuint program, const GLchar* name);
typedef void (*GLUNIFORMMATRIX4FVPROC)(GLint location, GLsizei count, GLboolean transpose, const GLfloat* value);
typedef void (*GLUNIFORM1FPROC)(GLint location, GLfloat v0);
typedef void (*GLUNIFORM1IPROC)(GLint location, GLint v0);
typedef void (*GLUNIFORM3FPROC)(GLint location, GLfloat v0, GLfloat v1, GLfloat v2);
typedef void (*GLUNIFORM3FVPROC)(GLint location, GLsizei count, const GLfloat* value);

// Global function pointers
GLUSEPROGRAMPROC glUseProgramPtr = NULL;
GLCREATESHADERPROC glCreateShaderPtr = NULL;
GLSHADERSOURCEPROC glShaderSourcePtr = NULL;
GLCOMPILESHADERPROC glCompileShaderPtr = NULL;
GLCREATEPROGRAMPROC glCreateProgramPtr = NULL;
GLATTACHSHADERPROC glAttachShaderPtr = NULL;
GLLINKPROGRAMPROC glLinkProgramPtr = NULL;
GLDELETESHADERPROC glDeleteShaderPtr = NULL;
GLDELETEPROGRAMPROC glDeleteProgramPtr = NULL;
GLGETSHADERIVPROC glGetShaderivPtr = NULL;
GLGETSHADERINFOLOGPROC glGetShaderInfoLogPtr = NULL;
GLGETPROGRAMIVPROC glGetProgramivPtr = NULL;
GLGETPROGRAMINFOLOGPROC glGetProgramInfoLogPtr = NULL;
GLGETUNIFORMLOCATIONPROC glGetUniformLocationPtr = NULL;
GLUNIFORMMATRIX4FVPROC glUniformMatrix4fvPtr = NULL;
GLUNIFORM1FPROC glUniform1fPtr = NULL;
GLUNIFORM1IPROC glUniform1iPtr = NULL;
GLUNIFORM3FPROC glUniform3fPtr = NULL;
GLUNIFORM3FVPROC glUniform3fvPtr = NULL;

// Global variables for animation and viewing
static float rotationAngleX = 0.0f;
static float rotationAngleY = 0.0f;
static float rotationAngleZ = 0.0f;
static bool isAnimating = true;
static float timeElapsed = 0.0f;
static bool useWoodShader = true; // Toggle between wood and gradient shaders

// Shader program
GLuint woodShaderProgram = 0;
GLuint gradientShaderProgram = 0;

// Lighting parameters
static GLfloat lightPosition[] = { 3.0f, 4.0f, 5.0f, 1.0f };
static GLfloat lightPosition2[] = { -2.0f, 2.0f, -3.0f, 1.0f };

// Initialize OpenGL function pointers
void initGLFunctions() {
#ifdef __APPLE__
    // On macOS, these functions are available directly
    glUseProgramPtr = (GLUSEPROGRAMPROC)glUseProgram;
    glCreateShaderPtr = (GLCREATESHADERPROC)glCreateShader;
    glShaderSourcePtr = (GLSHADERSOURCEPROC)glShaderSource;
    glCompileShaderPtr = (GLCOMPILESHADERPROC)glCompileShader;
    glCreateProgramPtr = (GLCREATEPROGRAMPROC)glCreateProgram;
    glAttachShaderPtr = (GLATTACHSHADERPROC)glAttachShader;
    glLinkProgramPtr = (GLLINKPROGRAMPROC)glLinkProgram;
    glDeleteShaderPtr = (GLDELETESHADERPROC)glDeleteShader;
    glDeleteProgramPtr = (GLDELETEPROGRAMPROC)glDeleteProgram;
    glGetShaderivPtr = (GLGETSHADERIVPROC)glGetShaderiv;
    glGetShaderInfoLogPtr = (GLGETSHADERINFOLOGPROC)glGetShaderInfoLog;
    glGetProgramivPtr = (GLGETPROGRAMIVPROC)glGetProgramiv;
    glGetProgramInfoLogPtr = (GLGETPROGRAMINFOLOGPROC)glGetProgramInfoLog;
    glGetUniformLocationPtr = (GLGETUNIFORMLOCATIONPROC)glGetUniformLocation;
    glUniformMatrix4fvPtr = (GLUNIFORMMATRIX4FVPROC)glUniformMatrix4fv;
    glUniform1fPtr = (GLUNIFORM1FPROC)glUniform1f;
    glUniform1iPtr = (GLUNIFORM1IPROC)glUniform1i;
    glUniform3fPtr = (GLUNIFORM3FPROC)glUniform3f;
    glUniform3fvPtr = (GLUNIFORM3FVPROC)glUniform3fv;
#else
    // On Linux, trying to get function pointers
    glUseProgramPtr = (GLUSEPROGRAMPROC)glutGetProcAddress("glUseProgram");
    glCreateShaderPtr = (GLCREATESHADERPROC)glutGetProcAddress("glCreateShader");
    glShaderSourcePtr = (GLSHADERSOURCEPROC)glutGetProcAddress("glShaderSource");
    glCompileShaderPtr = (GLCOMPILESHADERPROC)glutGetProcAddress("glCompileShader");
    glCreateProgramPtr = (GLCREATEPROGRAMPROC)glutGetProcAddress("glCreateProgram");
    glAttachShaderPtr = (GLATTACHSHADERPROC)glutGetProcAddress("glAttachShader");
    glLinkProgramPtr = (GLLINKPROGRAMPROC)glutGetProcAddress("glLinkProgram");
    glDeleteShaderPtr = (GLDELETESHADERPROC)glutGetProcAddress("glDeleteShader");
    glDeleteProgramPtr = (GLDELETEPROGRAMPROC)glutGetProcAddress("glDeleteProgram");
    glGetShaderivPtr = (GLGETSHADERIVPROC)glutGetProcAddress("glGetShaderiv");
    glGetShaderInfoLogPtr = (GLGETSHADERINFOLOGPROC)glutGetProcAddress("glGetShaderInfoLog");
    glGetProgramivPtr = (GLGETPROGRAMIVPROC)glutGetProcAddress("glGetProgramiv");
    glGetProgramInfoLogPtr = (GLGETPROGRAMINFOLOGPROC)glutGetProcAddress("glGetProgramInfoLog");
    glGetUniformLocationPtr = (GLGETUNIFORMLOCATIONPROC)glutGetProcAddress("glGetUniformLocation");
    glUniformMatrix4fvPtr = (GLUNIFORMMATRIX4FVPROC)glutGetProcAddress("glUniformMatrix4fv");
    glUniform1fPtr = (GLUNIFORM1FPROC)glutGetProcAddress("glUniform1f");
    glUniform1iPtr = (GLUNIFORM1IPROC)glutGetProcAddress("glUniform1i");
    glUniform3fPtr = (GLUNIFORM3FPROC)glutGetProcAddress("glUniform3f");
    glUniform3fvPtr = (GLUNIFORM3FVPROC)glutGetProcAddress("glUniform3fv");
#endif
}

// Vertex shader source - compatible with OpenGL 2.1
const char* vertexShaderSource = 
    "#version 120\n"
    "varying vec3 FragPos;\n"
    "varying vec3 Normal;\n"
    "varying vec2 TexCoord;\n"
    "void main() {\n"
    "    FragPos = vec3(gl_ModelViewMatrix * gl_Vertex);\n"
    "    Normal = gl_NormalMatrix * gl_Normal;\n"
    "    TexCoord = gl_MultiTexCoord0.xy;\n"
    "    gl_Position = ftransform();\n"
    "}\n";

// Wood grain fragment shader
const char* woodFragmentShader = 
    "#version 120\n"
    "varying vec3 FragPos;\n"
    "varying vec3 Normal;\n"
    "varying vec2 TexCoord;\n"
    "uniform vec3 lightPos;\n"
    "uniform vec3 lightColor;\n"
    "uniform vec3 viewPos;\n"
    "uniform float time;\n"
    "uniform int faceIndex;\n"
    "\n"
    "float hash(vec2 p) {\n"
    "    return fract(sin(dot(p, vec2(127.1, 311.7))) * 43758.5453);\n"
    "}\n"
    "\n"
    "float noise(vec2 p) {\n"
    "    vec2 i = floor(p);\n"
    "    vec2 f = fract(p);\n"
    "    f = f * f * (3.0 - 2.0 * f);\n"
    "    float a = hash(i);\n"
    "    float b = hash(i + vec2(1.0, 0.0));\n"
    "    float c = hash(i + vec2(0.0, 1.0));\n"
    "    float d = hash(i + vec2(1.0, 1.0));\n"
    "    return mix(mix(a, b, f.x), mix(c, d, f.x), f.y);\n"
    "}\n"
    "\n"
    "void main() {\n"
    "    float grain = noise(vec2(TexCoord.x * 10.0, TexCoord.y * 2.0 + time * 0.1));\n"
    "    grain += 0.5 * noise(vec2(TexCoord.x * 20.0, TexCoord.y * 4.0));\n"
    "    grain += 0.25 * noise(vec2(TexCoord.x * 40.0, TexCoord.y * 8.0));\n"
    "    \n"
    "    vec3 woodColor;\n"
    "    if (faceIndex == 0) {\n"
    "        woodColor = mix(vec3(0.4, 0.2, 0.1), vec3(0.6, 0.3, 0.15), grain);\n"
    "    } else if (faceIndex == 1) {\n"
    "        woodColor = mix(vec3(0.8, 0.6, 0.4), vec3(0.9, 0.7, 0.5), grain);\n"
    "    } else if (faceIndex == 2) {\n"
    "        woodColor = mix(vec3(0.5, 0.1, 0.1), vec3(0.7, 0.2, 0.2), grain);\n"
    "    } else if (faceIndex == 3) {\n"
    "        woodColor = mix(vec3(0.3, 0.2, 0.1), vec3(0.4, 0.3, 0.15), grain);\n"
    "    } else if (faceIndex == 4) {\n"
    "        woodColor = mix(vec3(0.5, 0.0, 0.0), vec3(0.7, 0.1, 0.1), grain);\n"
    "    } else {\n"
    "        woodColor = mix(vec3(0.6, 0.4, 0.2), vec3(0.8, 0.6, 0.3), grain);\n"
    "    }\n"
    "    \n"
    "    vec3 norm = normalize(Normal);\n"
    "    vec3 lightDir = normalize(lightPos - FragPos);\n"
    "    float diff = max(dot(norm, lightDir), 0.0);\n"
    "    vec3 diffuse = diff * lightColor;\n"
    "    vec3 ambient = 0.3 * woodColor;\n"
    "    vec3 viewDir = normalize(viewPos - FragPos);\n"
    "    vec3 reflectDir = reflect(-lightDir, norm);\n"
    "    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32.0);\n"
    "    vec3 specular = 0.5 * spec * lightColor;\n"
    "    vec3 result = (ambient + diffuse) * woodColor + specular;\n"
    "    gl_FragColor = vec4(result, 1.0);\n"
    "}\n";

// Gradient and pattern fragment shader
const char* gradientFragmentShader = 
    "#version 120\n"
    "varying vec3 FragPos;\n"
    "varying vec3 Normal;\n"
    "varying vec2 TexCoord;\n"
    "uniform vec3 lightPos;\n"
    "uniform vec3 lightColor;\n"
    "uniform vec3 viewPos;\n"
    "uniform float time;\n"
    "uniform int faceIndex;\n"
    "\n"
    "void main() {\n"
    "    vec3 color;\n"
    "    \n"
    "    if (faceIndex == 0) {\n"
    "        color = vec3(\n"
    "            sin(TexCoord.x * 3.14159 * 2.0 + time) * 0.5 + 0.5,\n"
    "            sin(TexCoord.y * 3.14159 * 2.0 + time + 2.0) * 0.5 + 0.5,\n"
    "            sin((TexCoord.x + TexCoord.y) * 3.14159 * 2.0 + time + 4.0) * 0.5 + 0.5\n"
    "        );\n"
    "    } else if (faceIndex == 1) {\n"
    "        float checker = mod(floor(TexCoord.x * 8.0) + floor(TexCoord.y * 8.0) + floor(time), 2.0);\n"
    "        color = checker > 0.5 ? vec3(0.2, 0.2, 0.8) : vec3(0.8, 0.8, 0.2);\n"
    "    } else if (faceIndex == 2) {\n"
    "        float dist = length(TexCoord - vec2(0.5, 0.5)) * 4.0;\n"
    "        float rings = sin(dist * 8.0 - time * 2.0) * 0.5 + 0.5;\n"
    "        color = mix(vec3(0.1, 0.5, 0.2), vec3(0.8, 0.9, 0.3), rings);\n"
    "    } else if (faceIndex == 3) {\n"
    "        float diamond = abs(TexCoord.x - 0.5) + abs(TexCoord.y - 0.5);\n"
    "        diamond = sin(diamond * 6.0 - time) * 0.5 + 0.5;\n"
    "        color = mix(vec3(0.7, 0.2, 0.7), vec3(0.3, 0.8, 0.8), diamond);\n"
    "    } else if (faceIndex == 4) {\n"
    "        vec2 cell = floor(TexCoord * 5.0);\n"
    "        vec2 offset = vec2(sin(cell.x * 12.9898 + cell.y * 78.233 + time) * 0.5 + 0.5,\n"
    "                          cos(cell.y * 12.9898 + cell.x * 78.233 + time) * 0.5 + 0.5);\n"
    "        color = vec3(offset.x, offset.y, 0.5 + 0.5 * sin(time + length(cell)));\n"
    "    } else {\n"
    "        float waves = sin(TexCoord.x * 10.0 + time) * cos(TexCoord.y * 10.0 + time * 0.7);\n"
    "        waves += sin(TexCoord.y * 15.0 - time * 0.5) * cos(TexCoord.x * 15.0 + time * 0.3);\n"
    "        color = vec3(0.5 + 0.5 * sin(waves + 0.0), \n"
    "                   0.5 + 0.5 * sin(waves + 2.0),\n"
    "                   0.5 + 0.5 * sin(waves + 4.0));\n"
    "    }\n"
    "    \n"
    "    vec3 norm = normalize(Normal);\n"
    "    vec3 lightDir = normalize(lightPos - FragPos);\n"
    "    float diff = max(dot(norm, lightDir), 0.0);\n"
    "    vec3 diffuse = diff * lightColor;\n"
    "    vec3 ambient = 0.2 * color;\n"
    "    vec3 viewDir = normalize(viewPos - FragPos);\n"
    "    vec3 reflectDir = reflect(-lightDir, norm);\n"
    "    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32.0);\n"
    "    vec3 specular = 0.5 * spec * lightColor;\n"
    "    vec3 result = (ambient + diffuse) * color + specular;\n"
    "    gl_FragColor = vec4(result, 1.0);\n"
    "}\n";

// Function to compile shader
GLuint compileShader(GLenum type, const char* source) {
    if (!glCreateShaderPtr) return 0;
    
    GLuint shader = glCreateShaderPtr(type);
    glShaderSourcePtr(shader, 1, &source, NULL);
    glCompileShaderPtr(shader);
    
    GLint success;
    glGetShaderivPtr(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetShaderInfoLogPtr(shader, 512, NULL, infoLog);
        printf("Shader compilation error: %s\n", infoLog);
        return 0;
    }
    
    return shader;
}

// Function to create shader program
GLuint createShaderProgram(const char* vertexSource, const char* fragmentSource) {
    if (!glCreateProgramPtr) return 0;
    
    GLuint vertexShader = compileShader(GL_VERTEX_SHADER, vertexSource);
    GLuint fragmentShader = compileShader(GL_FRAGMENT_SHADER, fragmentSource);
    
    if (!vertexShader || !fragmentShader) return 0;
    
    GLuint program = glCreateProgramPtr();
    glAttachShaderPtr(program, vertexShader);
    glAttachShaderPtr(program, fragmentShader);
    glLinkProgramPtr(program);
    
    GLint success;
    glGetProgramivPtr(program, GL_LINK_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetProgramInfoLogPtr(program, 512, NULL, infoLog);
        printf("Program linking error: %s\n", infoLog);
        return 0;
    }
    
    glDeleteShaderPtr(vertexShader);
    glDeleteShaderPtr(fragmentShader);
    
    return program;
}

// Function to set shader uniforms
void setShaderUniforms(GLuint program) {
    if (!program || !glUseProgramPtr) return;
    
    glUseProgramPtr(program);
    
    float model[16], view[16], proj[16];
    glGetFloatv(GL_MODELVIEW_MATRIX, model);
    glGetFloatv(GL_PROJECTION_MATRIX, proj);
    
    // View matrix (identity for now since we're using fixed-function camera)
    float viewMat[16] = {1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1};
    
    GLint lightPosLoc = glGetUniformLocationPtr(program, "lightPos");
    GLint lightColorLoc = glGetUniformLocationPtr(program, "lightColor");
    GLint viewPosLoc = glGetUniformLocationPtr(program, "viewPos");
    GLint timeLoc = glGetUniformLocationPtr(program, "time");
    
    if (lightPosLoc != -1) glUniform3fvPtr(lightPosLoc, 1, lightPosition);
    if (lightColorLoc != -1) glUniform3fPtr(lightColorLoc, 1.0f, 1.0f, 1.0f);
    if (viewPosLoc != -1) glUniform3fPtr(viewPosLoc, 4.5f, 3.5f, 6.0f);
    if (timeLoc != -1) glUniform1fPtr(timeLoc, timeElapsed);
}

// Draw the cube with shaders
void drawCube() {
    float size = 1.8f;
    float h = size / 2.0f;
    
    struct Face {
        float vertices[4][3];
        float normals[3];
        float texCoords[4][2];
    };
    
    Face faces[6] = {
        {{{-h,-h,h}, {h,-h,h}, {h,h,h}, {-h,h,h}}, {0,0,1}, {{0,0},{1,0},{1,1},{0,1}}},
        {{{h,-h,-h}, {-h,-h,-h}, {-h,h,-h}, {h,h,-h}}, {0,0,-1}, {{0,0},{1,0},{1,1},{0,1}}},
        {{{-h,h,-h}, {-h,h,h}, {h,h,h}, {h,h,-h}}, {0,1,0}, {{0,0},{1,0},{1,1},{0,1}}},
        {{{-h,-h,h}, {-h,-h,-h}, {h,-h,-h}, {h,-h,h}}, {0,-1,0}, {{0,0},{1,0},{1,1},{0,1}}},
        {{{h,-h,-h}, {h,-h,h}, {h,h,h}, {h,h,-h}}, {1,0,0}, {{0,0},{1,0},{1,1},{0,1}}},
        {{{-h,-h,h}, {-h,-h,-h}, {-h,h,-h}, {-h,h,h}}, {-1,0,0}, {{0,0},{1,0},{1,1},{0,1}}}
    };
    
    for (int i = 0; i < 6; i++) {
        // Alternate between wood and gradient shaders
        GLuint currentShader;
        if (useWoodShader) {
            currentShader = (i % 2 == 0) ? woodShaderProgram : gradientShaderProgram;
        } else {
            currentShader = (i % 2 == 0) ? gradientShaderProgram : woodShaderProgram;
        }
        
        if (currentShader && glUseProgramPtr) {
            glUseProgramPtr(currentShader);
            
            // Set face index uniform
            GLint faceIndexLoc = glGetUniformLocationPtr(currentShader, "faceIndex");
            if (faceIndexLoc != -1) glUniform1iPtr(faceIndexLoc, i);
            
            // Set other uniforms
            setShaderUniforms(currentShader);
        } else {
            // Fallback to fixed-function pipeline
            glUseProgramPtr(0);
            float colors[6][3] = {
                {1.0f, 0.2f, 0.2f}, {0.2f, 1.0f, 0.2f}, {0.2f, 0.2f, 1.0f},
                {1.0f, 1.0f, 0.2f}, {1.0f, 0.2f, 1.0f}, {0.2f, 1.0f, 1.0f}
            };
            glColor3fv(colors[i]);
        }
        
        glBegin(GL_QUADS);
        glNormal3fv(faces[i].normals);
        for (int j = 0; j < 4; j++) {
            glTexCoord2fv(faces[i].texCoords[j]);
            glVertex3fv(faces[i].vertices[j]);
        }
        glEnd();
    }
    
    if (glUseProgramPtr) glUseProgramPtr(0);
}

// Draw glowing edges
void drawGlowingEdges() {
    glUseProgramPtr(0);
    glDisable(GL_LIGHTING);
    glLineWidth(3.0f);
    
    float size = 1.8f;
    float h = size / 2.0f;
    
    float edges[12][2][3] = {
        {{-h,-h,h}, {h,-h,h}}, {{h,-h,h}, {h,-h,-h}},
        {{h,-h,-h}, {-h,-h,-h}}, {{-h,-h,-h}, {-h,-h,h}},
        {{-h,h,h}, {h,h,h}}, {{h,h,h}, {h,h,-h}},
        {{h,h,-h}, {-h,h,-h}}, {{-h,h,-h}, {-h,h,h}},
        {{-h,-h,h}, {-h,h,h}}, {{h,-h,h}, {h,h,h}},
        {{h,-h,-h}, {h,h,-h}}, {{-h,-h,-h}, {-h,h,-h}}
    };
    
    glBegin(GL_LINES);
    for (int i = 0; i < 12; i++) {
        float t = (float)i / 11.0f;
        float r = 0.5f + 0.5f * sin(timeElapsed * 2.0f + t * 6.28f);
        float g = 0.5f + 0.5f * sin(timeElapsed * 2.0f + t * 6.28f + 2.09f);
        float b = 0.5f + 0.5f * sin(timeElapsed * 2.0f + t * 6.28f + 4.18f);
        glColor3f(r, g, b);
        glVertex3fv(edges[i][0]);
        glVertex3fv(edges[i][1]);
    }
    glEnd();
    
    glEnable(GL_LIGHTING);
}

// Display callback
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    
    gluLookAt(4.5f, 3.5f, 6.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
    
    glRotatef(rotationAngleX, 1.0f, 0.3f, 0.1f);
    glRotatef(rotationAngleY, 0.2f, 1.0f, 0.2f);
    glRotatef(rotationAngleZ, 0.1f, 0.2f, 1.0f);
    
    drawCube();
    drawGlowingEdges();
    
    glutSwapBuffers();
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0f, (float)w / (float)h, 0.1f, 100.0f);
    glMatrixMode(GL_MODELVIEW);
}

void timer(int value) {
    if (isAnimating) {
        rotationAngleX += 1.2f;
        rotationAngleY += 0.8f;
        rotationAngleZ += 0.5f;
        timeElapsed += 0.016f;
        
        if (rotationAngleX > 360.0f) rotationAngleX -= 360.0f;
        if (rotationAngleY > 360.0f) rotationAngleY -= 360.0f;
        if (rotationAngleZ > 360.0f) rotationAngleZ -= 360.0f;
    }
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case ' ':
            isAnimating = !isAnimating;
            printf("Animation %s\n", isAnimating ? "▶ RESUMED" : "⏸ PAUSED");
            break;
        case 'r':
        case 'R':
            rotationAngleX = rotationAngleY = rotationAngleZ = 0.0f;
            timeElapsed = 0.0f;
            printf("Reset rotation and time\n");
            break;
        case '1':
            useWoodShader = true;
            printf("Wood textures enabled for alternating faces\n");
            break;
        case '2':
            useWoodShader = false;
            printf("Gradient effects enabled for alternating faces\n");
            break;
        case 27:
            if (woodShaderProgram) glDeleteProgramPtr(woodShaderProgram);
            if (gradientShaderProgram) glDeleteProgramPtr(gradientShaderProgram);
            exit(0);
            break;
    }
    glutPostRedisplay();
}

void initGL() {
    initGLFunctions();
    
    glClearColor(0.05f, 0.05f, 0.1f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    
    glLightfv(GL_LIGHT0, GL_POSITION, lightPosition);
    GLfloat lightAmbient[] = { 0.3f, 0.3f, 0.3f, 1.0f };
    GLfloat lightDiffuse[] = { 0.9f, 0.9f, 0.9f, 1.0f };
    GLfloat lightSpecular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmbient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDiffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, lightSpecular);
    
    // Create shader programs if supported
    if (glCreateShaderPtr) {
        woodShaderProgram = createShaderProgram(vertexShaderSource, woodFragmentShader);
        gradientShaderProgram = createShaderProgram(vertexShaderSource, gradientFragmentShader);
        
        if (woodShaderProgram && gradientShaderProgram) {
            printf("✅ Shaders loaded successfully!\n");
        } else {
            printf("⚠️  Shader loading failed, using fallback colors\n");
        }
    } else {
        printf("⚠️  Shaders not supported, using fallback colors\n");
    }
    
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
    glShadeModel(GL_SMOOTH);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(900, 700);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("🌈 Enhanced Shader Cube with Wood Textures & Gradient Effects 🌈");
    
    initGL();
    
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutTimerFunc(0, timer, 0);
    glutKeyboardFunc(keyboard);
    
    printf("\n========================================\n");
    printf("    🌈 ENHANCED SHADER CUBE 🌈\n");
    printf("========================================\n");
    printf("FEATURES:\n");
    printf("  • GLSL Shaders with real-time effects\n");
    printf("  • Procedural wood textures (6 types)\n");
    printf("  • Animated gradient patterns\n");
    printf("  • Time-dependent effects\n");
    printf("\nWOOD TYPES (Front, Top, Right):\n");
    printf("  Dark Oak, Cherry, Mahogany\n");
    printf("\nGRADIENT FACES (Back, Bottom, Left):\n");
    printf("  Maple, Walnut, Teak\n");
    printf("\nCONTROLS:\n");
    printf("  SPACE - Pause/Resume\n");
    printf("  R     - Reset all\n");
    printf("  1     - Original shader arrangement\n");
    printf("  2     - Swap shader arrangement\n");
    printf("  ESC   - Exit\n");
    printf("========================================\n\n");
    
    glutMainLoop();
    return 0;
}
