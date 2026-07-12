// enhanced_ring_shader.cpp
// Enhanced rotating ring with shaders, wood textures, and gradient effects
// Compile: g++ enhanced_ring_shader.cpp -o enhanced_ring_shader -lglut -lGL -lGLU
// Run: ./enhanced_ring_shader

#include <GL/glut.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <cmath>
#include <iostream>
#include <cstring>

// Global variables for animation control
float rotationX = 0.0f;
float rotationY = 0.0f;
float rotationZ = 0.0f;
float colorChange = 0.0f;
float timeElapsed = 0.0f;
bool animateRotation = true;
bool animateColor = true;
bool useShaderMode = true;

// Animation speeds
float rotationSpeedX = 2.0f;
float rotationSpeedY = 3.0f;
float rotationSpeedZ = 1.5f;

// Shader program handles
GLuint ringShaderProgram = 0;
GLuint markerShaderProgram = 0;

// Function pointer types for OpenGL shader functions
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
typedef void (*GLUNIFORM1FPROC)(GLint location, GLfloat v0);
typedef void (*GLUNIFORM1IPROC)(GLint location, GLint v0);
typedef void (*GLUNIFORM3FPROC)(GLint location, GLfloat v0, GLfloat v1, GLfloat v2);

// Global function pointers
GLCREATESHADERPROC glCreateShaderPtr = NULL;
GLSHADERSOURCEPROC glShaderSourcePtr = NULL;
GLCOMPILESHADERPROC glCompileShaderPtr = NULL;
GLCREATEPROGRAMPROC glCreateProgramPtr = NULL;
GLATTACHSHADERPROC glAttachShaderPtr = NULL;
GLLINKPROGRAMPROC glLinkProgramPtr = NULL;
GLUSEPROGRAMPROC glUseProgramPtr = NULL;
GLDELETESHADERPROC glDeleteShaderPtr = NULL;
GLDELETEPROGRAMPROC glDeleteProgramPtr = NULL;
GLGETSHADERIVPROC glGetShaderivPtr = NULL;
GLGETSHADERINFOLOGPROC glGetShaderInfoLogPtr = NULL;
GLGETPROGRAMIVPROC glGetProgramivPtr = NULL;
GLGETPROGRAMINFOLOGPROC glGetProgramInfoLogPtr = NULL;
GLGETUNIFORMLOCATIONPROC glGetUniformLocationPtr = NULL;
GLUNIFORM1FPROC glUniform1fPtr = NULL;
GLUNIFORM1IPROC glUniform1iPtr = NULL;
GLUNIFORM3FPROC glUniform3fPtr = NULL;

// Alternative: Define function prototypes for OpenGL extension functions
// This avoids the need for glutGetProcAddress
extern "C" {
    GLuint glCreateShader(GLenum type);
    void glShaderSource(GLuint shader, GLsizei count, const GLchar* const* string, const GLint* length);
    void glCompileShader(GLuint shader);
    GLuint glCreateProgram(void);
    void glAttachShader(GLuint program, GLuint shader);
    void glLinkProgram(GLuint program);
    void glUseProgram(GLuint program);
    void glDeleteShader(GLuint shader);
    void glDeleteProgram(GLuint program);
    void glGetShaderiv(GLuint shader, GLenum pname, GLint* params);
    void glGetShaderInfoLog(GLuint shader, GLsizei bufSize, GLsizei* length, GLchar* infoLog);
    void glGetProgramiv(GLuint program, GLenum pname, GLint* params);
    void glGetProgramInfoLog(GLuint program, GLsizei bufSize, GLsizei* length, GLchar* infoLog);
    GLint glGetUniformLocation(GLuint program, const GLchar* name);
    void glUniform1f(GLint location, GLfloat v0);
    void glUniform1i(GLint location, GLint v0);
    void glUniform3f(GLint location, GLfloat v0, GLfloat v1, GLfloat v2);
}

// Initialize OpenGL shader function pointers using direct linking
void initShaderFunctions() {
    // Try to get function pointers, but if not available, use direct function calls
    #ifdef GL_VERSION_2_0
    // If OpenGL 2.0 is supported, these functions should be available directly
    glCreateShaderPtr = (GLCREATESHADERPROC)glCreateShader;
    glShaderSourcePtr = (GLSHADERSOURCEPROC)glShaderSource;
    glCompileShaderPtr = (GLCOMPILESHADERPROC)glCompileShader;
    glCreateProgramPtr = (GLCREATEPROGRAMPROC)glCreateProgram;
    glAttachShaderPtr = (GLATTACHSHADERPROC)glAttachShader;
    glLinkProgramPtr = (GLLINKPROGRAMPROC)glLinkProgram;
    glUseProgramPtr = (GLUSEPROGRAMPROC)glUseProgram;
    glDeleteShaderPtr = (GLDELETESHADERPROC)glDeleteShader;
    glDeleteProgramPtr = (GLDELETEPROGRAMPROC)glDeleteProgram;
    glGetShaderivPtr = (GLGETSHADERIVPROC)glGetShaderiv;
    glGetShaderInfoLogPtr = (GLGETSHADERINFOLOGPROC)glGetShaderInfoLog;
    glGetProgramivPtr = (GLGETPROGRAMIVPROC)glGetProgramiv;
    glGetProgramInfoLogPtr = (GLGETPROGRAMINFOLOGPROC)glGetProgramInfoLog;
    glGetUniformLocationPtr = (GLGETUNIFORMLOCATIONPROC)glGetUniformLocation;
    glUniform1fPtr = (GLUNIFORM1FPROC)glUniform1f;
    glUniform1iPtr = (GLUNIFORM1IPROC)glUniform1i;
    glUniform3fPtr = (GLUNIFORM3FPROC)glUniform3f;
    #else
    // Fallback: try glutGetProcAddress if available
    #ifdef GLUT_API_VERSION
    glCreateShaderPtr = (GLCREATESHADERPROC)glutGetProcAddress("glCreateShader");
    glShaderSourcePtr = (GLSHADERSOURCEPROC)glutGetProcAddress("glShaderSource");
    glCompileShaderPtr = (GLCOMPILESHADERPROC)glutGetProcAddress("glCompileShader");
    glCreateProgramPtr = (GLCREATEPROGRAMPROC)glutGetProcAddress("glCreateProgram");
    glAttachShaderPtr = (GLATTACHSHADERPROC)glutGetProcAddress("glAttachShader");
    glLinkProgramPtr = (GLLINKPROGRAMPROC)glutGetProcAddress("glLinkProgram");
    glUseProgramPtr = (GLUSEPROGRAMPROC)glutGetProcAddress("glUseProgram");
    glDeleteShaderPtr = (GLDELETESHADERPROC)glutGetProcAddress("glDeleteShader");
    glDeleteProgramPtr = (GLDELETEPROGRAMPROC)glutGetProcAddress("glDeleteProgram");
    glGetShaderivPtr = (GLGETSHADERIVPROC)glutGetProcAddress("glGetShaderiv");
    glGetShaderInfoLogPtr = (GLGETSHADERINFOLOGPROC)glutGetProcAddress("glGetShaderInfoLog");
    glGetProgramivPtr = (GLGETPROGRAMIVPROC)glutGetProcAddress("glGetProgramiv");
    glGetProgramInfoLogPtr = (GLGETPROGRAMINFOLOGPROC)glutGetProcAddress("glGetProgramInfoLog");
    glGetUniformLocationPtr = (GLGETUNIFORMLOCATIONPROC)glutGetProcAddress("glGetUniformLocation");
    glUniform1fPtr = (GLUNIFORM1FPROC)glutGetProcAddress("glUniform1f");
    glUniform1iPtr = (GLUNIFORM1IPROC)glutGetProcAddress("glUniform1i");
    glUniform3fPtr = (GLUNIFORM3FPROC)glutGetProcAddress("glUniform3f");
    #endif
    #endif
}

// Vertex shader for ring - OpenGL 2.1 compatible
const char* ringVertexShader = 
    "#version 120\n"
    "varying vec3 FragPos;\n"
    "varying vec3 Normal;\n"
    "varying vec2 TexCoord;\n"
    "varying float Angle;\n"
    "\n"
    "void main() {\n"
    "    vec4 worldPos = gl_ModelViewMatrix * gl_Vertex;\n"
    "    FragPos = worldPos.xyz;\n"
    "    Normal = gl_NormalMatrix * gl_Normal;\n"
    "    TexCoord = gl_MultiTexCoord0.xy;\n"
    "    Angle = atan(gl_Vertex.z, gl_Vertex.x);\n"
    "    gl_Position = ftransform();\n"
    "}\n";

// Wood grain fragment shader for the ring
const char* ringWoodFragmentShader = 
    "#version 120\n"
    "varying vec3 FragPos;\n"
    "varying vec3 Normal;\n"
    "varying vec2 TexCoord;\n"
    "varying float Angle;\n"
    "\n"
    "uniform float time;\n"
    "uniform float colorPhase;\n"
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
    "    // Create wood grain pattern along the ring\n"
    "    float grain = noise(vec2(Angle * 5.0, TexCoord.y * 8.0 + time * 0.2));\n"
    "    grain += 0.5 * noise(vec2(Angle * 10.0, TexCoord.y * 16.0));\n"
    "    grain += 0.25 * noise(vec2(Angle * 20.0, TexCoord.y * 32.0));\n"
    "    \n"
    "    // Multiple wood colors that blend around the ring\n"
    "    vec3 wood1 = vec3(0.6, 0.3, 0.15);  // Oak\n"
    "    vec3 wood2 = vec3(0.8, 0.6, 0.4);   // Maple\n"
    "    vec3 wood3 = vec3(0.5, 0.1, 0.1);   // Cherry\n"
    "    vec3 wood4 = vec3(0.3, 0.2, 0.1);   // Walnut\n"
    "    \n"
    "    // Blend between different wood types based on angle\n"
    "    float blend = sin(Angle * 2.0 + time * 0.5) * 0.5 + 0.5;\n"
    "    vec3 woodColor = mix(mix(wood1, wood2, blend), mix(wood3, wood4, blend), \n"
    "                        sin(Angle * 3.0 + time * 0.3) * 0.5 + 0.5);\n"
    "    \n"
    "    // Apply grain to darken/brighten the wood\n"
    "    woodColor = mix(woodColor * 0.7, woodColor * 1.3, grain);\n"
    "    \n"
    "    // Lighting calculation\n"
    "    vec3 lightPos = vec3(3.0, 4.0, 5.0);\n"
    "    vec3 norm = normalize(Normal);\n"
    "    vec3 lightDir = normalize(lightPos - FragPos);\n"
    "    float diff = max(dot(norm, lightDir), 0.0);\n"
    "    \n"
    "    vec3 ambient = 0.3 * woodColor;\n"
    "    vec3 diffuse = diff * woodColor;\n"
    "    \n"
    "    // Add specular highlight\n"
    "    vec3 viewDir = normalize(-FragPos);\n"
    "    vec3 reflectDir = reflect(-lightDir, norm);\n"
    "    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32.0);\n"
    "    vec3 specular = 0.5 * spec * vec3(1.0);\n"
    "    \n"
    "    vec3 result = ambient + diffuse + specular;\n"
    "    gl_FragColor = vec4(result, 1.0);\n"
    "}\n";

// Gradient fragment shader for the markers
const char* markerGradientFragmentShader = 
    "#version 120\n"
    "varying vec3 FragPos;\n"
    "varying vec3 Normal;\n"
    "varying vec2 TexCoord;\n"
    "\n"
    "uniform float time;\n"
    "uniform float colorPhase;\n"
    "uniform vec3 baseColor;\n"
    "\n"
    "void main() {\n"
    "    // Create animated patterns for markers\n"
    "    float pattern = sin(TexCoord.x * 10.0 + time * 2.0) * cos(TexCoord.y * 10.0 + time * 1.5);\n"
    "    pattern += sin(TexCoord.y * 8.0 - time * 1.8) * 0.5;\n"
    "    \n"
    "    // Mix base color with animated pattern\n"
    "    vec3 color = baseColor + vec3(pattern * 0.3);\n"
    "    \n"
    "    // Lighting\n"
    "    vec3 lightPos = vec3(3.0, 4.0, 5.0);\n"
    "    vec3 norm = normalize(Normal);\n"
    "    vec3 lightDir = normalize(lightPos - FragPos);\n"
    "    float diff = max(dot(norm, lightDir), 0.0);\n"
    "    \n"
    "    vec3 ambient = 0.3 * color;\n"
    "    vec3 diffuse = diff * color;\n"
    "    \n"
    "    // Pulsing glow effect\n"
    "    float glow = sin(time * 3.0 + length(FragPos.xy)) * 0.5 + 0.5;\n"
    "    vec3 result = ambient + diffuse + vec3(glow * 0.2);\n"
    "    \n"
    "    gl_FragColor = vec4(result, 1.0);\n"
    "}\n";

// Compile shader
GLuint compileShader(GLenum type, const char* source) {
    if (!glCreateShaderPtr) {
        std::cout << "Shader creation function not available" << std::endl;
        return 0;
    }
    
    GLuint shader = glCreateShaderPtr(type);
    glShaderSourcePtr(shader, 1, &source, NULL);
    glCompileShaderPtr(shader);
    
    GLint success;
    glGetShaderivPtr(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetShaderInfoLogPtr(shader, 512, NULL, infoLog);
        std::cout << "Shader compilation error: " << infoLog << std::endl;
        glDeleteShaderPtr(shader);
        return 0;
    }
    return shader;
}

// Create shader program
GLuint createShaderProgram(const char* vertexSource, const char* fragmentSource) {
    if (!glCreateProgramPtr) {
        std::cout << "Program creation function not available" << std::endl;
        return 0;
    }
    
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
        std::cout << "Program linking error: " << infoLog << std::endl;
        glDeleteProgramPtr(program);
        return 0;
    }
    
    glDeleteShaderPtr(vertexShader);
    glDeleteShaderPtr(fragmentShader);
    
    return program;
}

// Function to draw the ring with shaders
void drawRing(float innerRadius, float outerRadius, float height, int segments) {
    float angleStep = 2.0f * M_PI / segments;
    
    if (useShaderMode && ringShaderProgram && glUseProgramPtr) {
        glUseProgramPtr(ringShaderProgram);
        
        // Set shader uniforms
        GLint timeLoc = glGetUniformLocationPtr(ringShaderProgram, "time");
        GLint colorPhaseLoc = glGetUniformLocationPtr(ringShaderProgram, "colorPhase");
        if (timeLoc != -1) glUniform1fPtr(timeLoc, timeElapsed);
        if (colorPhaseLoc != -1) glUniform1fPtr(colorPhaseLoc, colorChange);
    }
    
    for (int i = 0; i < segments; i++) {
        float angle1 = i * angleStep;
        float angle2 = (i + 1) * angleStep;
        
        float x1_outer = outerRadius * cos(angle1);
        float z1_outer = outerRadius * sin(angle1);
        float x1_inner = innerRadius * cos(angle1);
        float z1_inner = innerRadius * sin(angle1);
        
        float x2_outer = outerRadius * cos(angle2);
        float z2_outer = outerRadius * sin(angle2);
        float x2_inner = innerRadius * cos(angle2);
        float z2_inner = innerRadius * sin(angle2);
        
        // Top face with texture coordinates
        glBegin(GL_TRIANGLE_STRIP);
        glTexCoord2f((float)i/segments, 1.0f);
        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(x1_outer, height/2, z1_outer);
        glTexCoord2f((float)i/segments, 0.0f);
        glVertex3f(x1_inner, height/2, z1_inner);
        glTexCoord2f((float)(i+1)/segments, 1.0f);
        glVertex3f(x2_outer, height/2, z2_outer);
        glTexCoord2f((float)(i+1)/segments, 0.0f);
        glVertex3f(x2_inner, height/2, z2_inner);
        glEnd();
        
        // Bottom face
        glBegin(GL_TRIANGLE_STRIP);
        glTexCoord2f((float)i/segments, 1.0f);
        glNormal3f(0.0f, -1.0f, 0.0f);
        glVertex3f(x1_outer, -height/2, z1_outer);
        glTexCoord2f((float)i/segments, 0.0f);
        glVertex3f(x1_inner, -height/2, z1_inner);
        glTexCoord2f((float)(i+1)/segments, 1.0f);
        glVertex3f(x2_outer, -height/2, z2_outer);
        glTexCoord2f((float)(i+1)/segments, 0.0f);
        glVertex3f(x2_inner, -height/2, z2_inner);
        glEnd();
        
        // Outer wall
        float nx_outer1 = cos(angle1);
        float nz_outer1 = sin(angle1);
        float nx_outer2 = cos(angle2);
        float nz_outer2 = sin(angle2);
        
        glBegin(GL_QUADS);
        glTexCoord2f(0.0f, 1.0f);
        glNormal3f(nx_outer1, 0.0f, nz_outer1);
        glVertex3f(x1_outer, height/2, z1_outer);
        glTexCoord2f(1.0f, 1.0f);
        glNormal3f(nx_outer2, 0.0f, nz_outer2);
        glVertex3f(x2_outer, height/2, z2_outer);
        glTexCoord2f(1.0f, 0.0f);
        glNormal3f(nx_outer2, 0.0f, nz_outer2);
        glVertex3f(x2_outer, -height/2, z2_outer);
        glTexCoord2f(0.0f, 0.0f);
        glNormal3f(nx_outer1, 0.0f, nz_outer1);
        glVertex3f(x1_outer, -height/2, z1_outer);
        glEnd();
        
        // Inner wall
        glBegin(GL_QUADS);
        glTexCoord2f(0.0f, 1.0f);
        glNormal3f(-nx_outer1, 0.0f, -nz_outer1);
        glVertex3f(x1_inner, height/2, z1_inner);
        glTexCoord2f(1.0f, 1.0f);
        glNormal3f(-nx_outer2, 0.0f, -nz_outer2);
        glVertex3f(x2_inner, height/2, z2_inner);
        glTexCoord2f(1.0f, 0.0f);
        glNormal3f(-nx_outer2, 0.0f, -nz_outer2);
        glVertex3f(x2_inner, -height/2, z2_inner);
        glTexCoord2f(0.0f, 0.0f);
        glNormal3f(-nx_outer1, 0.0f, -nz_outer1);
        glVertex3f(x1_inner, -height/2, z1_inner);
        glEnd();
    }
    
    if (glUseProgramPtr) glUseProgramPtr(0);
}

// Draw coordinate axes
void drawAxes() {
    glDisable(GL_LIGHTING);
    if (glUseProgramPtr) glUseProgramPtr(0);
    glBegin(GL_LINES);
    glColor3f(1.0f, 0.0f, 0.0f);
    glVertex3f(-3.0f, 0.0f, 0.0f);
    glVertex3f(3.0f, 0.0f, 0.0f);
    
    glColor3f(0.0f, 1.0f, 0.0f);
    glVertex3f(0.0f, -3.0f, 0.0f);
    glVertex3f(0.0f, 3.0f, 0.0f);
    
    glColor3f(0.0f, 0.0f, 1.0f);
    glVertex3f(0.0f, 0.0f, -3.0f);
    glVertex3f(0.0f, 0.0f, 3.0f);
    glEnd();
    glEnable(GL_LIGHTING);
}

// Draw reference cube wireframe
void drawReferenceCube() {
    glDisable(GL_LIGHTING);
    if (glUseProgramPtr) glUseProgramPtr(0);
    glColor3f(0.5f, 0.5f, 0.5f);
    glutWireCube(2.5);
    glEnable(GL_LIGHTING);
}

// Timer for rotation animation
void rotationTimer(int value) {
    if (animateRotation) {
        rotationX += rotationSpeedX;
        rotationY += rotationSpeedY;
        rotationZ += rotationSpeedZ;
        timeElapsed += 0.016f;
        
        if (rotationX > 360.0f) rotationX -= 360.0f;
        if (rotationY > 360.0f) rotationY -= 360.0f;
        if (rotationZ > 360.0f) rotationZ -= 360.0f;
        
        static int frameCount = 0;
        if (++frameCount >= 60) {
            std::cout << "Rotation - X: " << rotationX 
                      << "° Y: " << rotationY 
                      << "° Z: " << rotationZ 
                      << "° Time: " << timeElapsed << "s" << std::endl;
            frameCount = 0;
        }
    }
    glutPostRedisplay();
    glutTimerFunc(16, rotationTimer, 0);
}

// Timer for color animation
void colorTimer(int value) {
    if (animateColor) {
        colorChange += 0.03f;
        if (colorChange > 2.0f * M_PI) {
            colorChange -= 2.0f * M_PI;
        }
    }
    glutPostRedisplay();
    glutTimerFunc(50, colorTimer, 0);
}

// Display callback
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    
    gluLookAt(4.0, 3.0, 5.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);
    
    drawAxes();
    drawReferenceCube();
    
    glPushMatrix();
    
    // Apply 3D rotation
    glRotatef(rotationX, 1.0f, 0.0f, 0.0f);
    glRotatef(rotationY, 0.0f, 1.0f, 0.0f);
    glRotatef(rotationZ, 0.0f, 0.0f, 1.0f);
    
    // Dynamic color for fallback
    float red = (sin(colorChange) + 1.0f) / 2.0f;
    float green = (sin(colorChange + 2.094f) + 1.0f) / 2.0f;
    float blue = (sin(colorChange + 4.188f) + 1.0f) / 2.0f;
    
    if (!useShaderMode || !ringShaderProgram) {
        glColor3f(red, green, blue);
    }
    
    // Material properties
    GLfloat mat_specular[] = { 1.0, 1.0, 1.0, 1.0 };
    GLfloat mat_shininess[] = { 50.0 };
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);
    
    // Draw the ring
    drawRing(0.8f, 1.5f, 0.3f, 50);
    
    // Draw animated markers with gradient shader
    glDisable(GL_LIGHTING);
    
    for (int i = 0; i < 6; i++) {
        float angle = i * M_PI * 2.0f / 6.0f;
        float x = 1.15f * cos(angle);
        float z = 1.15f * sin(angle);
        
        if (useShaderMode && markerShaderProgram && glUseProgramPtr) {
            glUseProgramPtr(markerShaderProgram);
            
            // Set marker-specific uniforms
            GLint timeLoc = glGetUniformLocationPtr(markerShaderProgram, "time");
            GLint colorPhaseLoc = glGetUniformLocationPtr(markerShaderProgram, "colorPhase");
            GLint baseColorLoc = glGetUniformLocationPtr(markerShaderProgram, "baseColor");
            
            if (timeLoc != -1) glUniform1fPtr(timeLoc, timeElapsed);
            if (colorPhaseLoc != -1) glUniform1fPtr(colorPhaseLoc, colorChange);
            
            // Different base colors for each marker
            float markerColors[6][3] = {
                {1.0f, 0.2f, 0.2f}, {0.2f, 1.0f, 0.2f}, {0.2f, 0.2f, 1.0f},
                {1.0f, 1.0f, 0.2f}, {1.0f, 0.2f, 1.0f}, {0.2f, 1.0f, 1.0f}
            };
            if (baseColorLoc != -1) glUniform3fPtr(baseColorLoc, markerColors[i][0], markerColors[i][1], markerColors[i][2]);
        } else {
            // Fallback colors
            float markerRed = (i == 0) ? 1.0f : (i == 1) ? 1.0f : (i == 2) ? 0.0f : 0.0f;
            float markerGreen = (i == 0) ? 0.0f : (i == 1) ? 1.0f : (i == 2) ? 1.0f : 0.5f;
            float markerBlue = (i == 0) ? 0.0f : (i == 1) ? 0.0f : (i == 2) ? 1.0f : 0.5f;
            glColor3f(markerRed, markerGreen, markerBlue);
        }
        
        // Draw textured marker
        glBegin(GL_QUADS);
        glTexCoord2f(0.0f, 0.0f);
        glNormal3f(cos(angle), 0.0f, sin(angle));
        glVertex3f(x - 0.08f, 0.25f, z - 0.08f);
        glTexCoord2f(1.0f, 0.0f);
        glVertex3f(x + 0.08f, 0.25f, z + 0.08f);
        glTexCoord2f(1.0f, 1.0f);
        glVertex3f(x + 0.08f, -0.25f, z + 0.08f);
        glTexCoord2f(0.0f, 1.0f);
        glVertex3f(x - 0.08f, -0.25f, z - 0.08f);
        glEnd();
    }
    
    if (glUseProgramPtr) glUseProgramPtr(0);
    glEnable(GL_LIGHTING);
    
    glPopMatrix();
    glutSwapBuffers();
}

// Reshape callback
void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (double)w / (double)h, 1.0, 100.0);
    glMatrixMode(GL_MODELVIEW);
}

// Keyboard callback
void keyboard(unsigned char key, int x, int y) {
    switch(key) {
        case 's':
        case 'S':
            useShaderMode = !useShaderMode;
            std::cout << "Shader mode: " << (useShaderMode ? "ON" : "OFF - using fallback colors") << std::endl;
            break;
        case 'r':
        case 'R':
            animateRotation = !animateRotation;
            std::cout << "Cube-like rotation: " << (animateRotation ? "ON" : "OFF") << std::endl;
            break;
        case 'c':
        case 'C':
            animateColor = !animateColor;
            std::cout << "Color animation: " << (animateColor ? "ON" : "OFF") << std::endl;
            break;
        case 'x':
        case 'X':
            rotationSpeedX += 0.5f;
            std::cout << "X rotation speed: " << rotationSpeedX << "°/frame" << std::endl;
            break;
        case 'y':
        case 'Y':
            rotationSpeedY += 0.5f;
            std::cout << "Y rotation speed: " << rotationSpeedY << "°/frame" << std::endl;
            break;
        case 'z':
        case 'Z':
            rotationSpeedZ += 0.5f;
            std::cout << "Z rotation speed: " << rotationSpeedZ << "°/frame" << std::endl;
            break;
        case '0':
            rotationX = rotationY = rotationZ = 0.0f;
            timeElapsed = 0.0f;
            std::cout << "Reset rotation angles and time" << std::endl;
            break;
        case 27:
            if (ringShaderProgram && glDeleteProgramPtr) glDeleteProgramPtr(ringShaderProgram);
            if (markerShaderProgram && glDeleteProgramPtr) glDeleteProgramPtr(markerShaderProgram);
            exit(0);
            break;
    }
}

// Initialize OpenGL
void init() {
    initShaderFunctions();
    
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
    
    GLfloat light_position[] = { 2.0, 3.0, 4.0, 1.0 };
    GLfloat light_ambient[] = { 0.3, 0.3, 0.3, 1.0 };
    GLfloat light_diffuse[] = { 1.0, 1.0, 1.0, 1.0 };
    
    glLightfv(GL_LIGHT0, GL_POSITION, light_position);
    glLightfv(GL_LIGHT0, GL_AMBIENT, light_ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse);
    
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glShadeModel(GL_SMOOTH);
    
    // Create shader programs
    if (glCreateShaderPtr) {
        ringShaderProgram = createShaderProgram(ringVertexShader, ringWoodFragmentShader);
        markerShaderProgram = createShaderProgram(ringVertexShader, markerGradientFragmentShader);
        
        if (ringShaderProgram && markerShaderProgram) {
            std::cout << "✅ Shaders loaded successfully!" << std::endl;
            std::cout << "   Ring: Wood grain texture with multiple wood types" << std::endl;
            std::cout << "   Markers: Animated gradient patterns" << std::endl;
        } else {
            std::cout << "⚠️  Shader loading failed, using fallback colors" << std::endl;
        }
    } else {
        std::cout << "⚠️  Shaders not supported, using fallback colors" << std::endl;
    }
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("🌈 Enhanced Ring with Shaders - Wood Texture & Gradient Effects 🌈");
    
    init();
    
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    
    glutTimerFunc(0, rotationTimer, 0);
    glutTimerFunc(0, colorTimer, 0);
    
    std::cout << "\n========================================" << std::endl;
    std::cout << "  🌈 ENHANCED RING WITH SHADERS 🌈" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "FEATURES:" << std::endl;
    std::cout << "  • Procedural wood grain on ring" << std::endl;
    std::cout << "  • Multiple wood types blending" << std::endl;
    std::cout << "  • Animated gradient markers" << std::endl;
    std::cout << "  • Time-dependent texture changes" << std::endl;
    std::cout << "  • Fallback colors if shaders unavailable" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "Controls:" << std::endl;
    std::cout << "  S/s - Toggle shader mode" << std::endl;
    std::cout << "  R/r - Toggle rotation" << std::endl;
    std::cout << "  C/c - Toggle color change" << std::endl;
    std::cout << "  X/x - Increase X rotation speed" << std::endl;
    std::cout << "  Y/y - Increase Y rotation speed" << std::endl;
    std::cout << "  Z/z - Increase Z rotation speed" << std::endl;
    std::cout << "  0   - Reset rotation" << std::endl;
    std::cout << "  ESC - Exit" << std::endl;
    std::cout << "========================================\n" << std::endl;
    
    glutMainLoop();
    
    return 0;
}
