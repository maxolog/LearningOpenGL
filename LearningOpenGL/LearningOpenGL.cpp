#include <cmath>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <shader_s.h>
#include <camera.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include <iostream>


void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
unsigned int loadTexture(char const * path);



// settings
const unsigned int SCR_WIDTH = 1200;
const unsigned int SCR_HEIGHT = 800;

//camera
Camera camera = glm::vec3(0.0f, 0.0f, 3.0f);
float lastX =  SCR_WIDTH / 2.0;
float lastY =  SCR_HEIGHT / 2.0;
bool firstMouse = true;

float deltaTime = 0.0f;	// Time between current frame and last frame
float lastFrame = 0.0f; // Time of last frame

// lighting
glm::vec3 lightPos(1.2f, 1.0f, 2.0f);


int main()
{
    // glfw: initialize and configure
    // ------------------------------
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif



// Get primary monitor AFTER GLFW initialization
    GLFWmonitor* monitor = glfwGetPrimaryMonitor();

    if (monitor == nullptr)
    {
        std::cout << "Failed to get primary monitor" << std::endl;
        glfwTerminate();
        return -1;
    }

    // Get monitor video mode
    const GLFWvidmode* mode = glfwGetVideoMode(monitor);

    if (mode == nullptr)
    {
        std::cout << "Failed to get monitor video mode" << std::endl;
        glfwTerminate();
        return -1;
    }

    // Set window hints based on monitor
    glfwWindowHint(GLFW_RED_BITS, mode->redBits);
    glfwWindowHint(GLFW_GREEN_BITS, mode->blueBits);
    glfwWindowHint(GLFW_BLUE_BITS, mode->greenBits);
    glfwWindowHint(GLFW_REFRESH_RATE, mode->refreshRate);

    // Create fullscreen window
    GLFWwindow* window = glfwCreateWindow(
        mode->width,
        mode->height,
        "Something",
        monitor,
        NULL
    );

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);

    // tell GLFW to capture our mouse
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);



    // glad: load all OpenGL function pointers
    // ---------------------------------------
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }


    // set up vertex data (and buffer(s)) and configure vertex attributes
    // ------------------------------------------------------------------
    //float vertices[] = {
    //     0.5f,  0.5f, 0.0f,  // top right
    //     0.5f, -0.5f, 0.0f,  // bottom right
    //    -0.5f, -0.5f, 0.0f,  // bottom left
    //    -0.5f,  0.5f, 0.0f  // top left 
    //};

    // configure global opengl state
    // -----------------------------
    glEnable(GL_DEPTH_TEST);


    // build and compile shader program using the shader class 
    //----------------------------------------------------------
    Shader changingColorTriangle("shaders/3.3.shaderSourceChangingColorTrig.vs", "shaders/3.3.fragmentSourceChangingColorTrig.fs");
    // creating shader program for the second triangle using shader class
    Shader rgbTriangle("shaders/3.3.shaderSourceRGBTrig.vs", "shaders/3.3.fragmentSourceRGBTrig.fs");
    //craeting shder program for the light source using the shader class
    Shader lightSource("shaders/3.3.shaderSourceLightSource.vs", "shaders/3.3.fragmentSourceLightSource.fs");
    //creating shader program for the lightning
    //Shader lightningShader("shaders/3.3.shaderSourceLightning.vs", "shaders/3.3.fragmentSourceLightning.fs");
    //creating shader program for multiple lights
    Shader lightningShader("shaders/3.3.shaderSourceMLightning.vs", "shaders/3.3.fragmentSourceMLightning.fs");

//     float vertRGBTriangle[] = {
//     // positions          // colors           // texture coords
//      0.5f,  0.5f, 0.0f,   1.0f, 0.0f, 0.0f,   1.0f, 0.0f,   // top right
//      0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 0.0f,   1.0f, 1.0f,   // bottom right
//     -0.5f, -0.5f, 0.0f,   0.0f, 0.0f, 1.0f,   0.0f, 1.0f,   // bottom left
//     -0.5f,  0.5f, 0.0f,   1.0f, 1.0f, 0.0f,   0.0f, 0.0f   // top left 
// };

    float vertRGBTriangle[] = {

    // Back face           //color             //uv         //normal position    
    -0.5f, -0.5f, -0.5f,   1.0f, 0.0f, 0.0f,   0.0f, 0.0f,  0.0f,  0.0f, -1.0f,
     0.5f, -0.5f, -0.5f,   0.0f, 1.0f, 0.0f,   1.0f, 0.0f,  0.0f,  0.0f, -1.0f,
     0.5f,  0.5f, -0.5f,   0.0f, 0.0f, 1.0f,   1.0f, 1.0f,  0.0f,  0.0f, -1.0f,

     0.5f,  0.5f, -0.5f,   0.0f, 0.0f, 1.0f,   1.0f, 1.0f,  0.0f,  0.0f, -1.0f,
    -0.5f,  0.5f, -0.5f,   1.0f, 1.0f, 0.0f,   0.0f, 1.0f,  0.0f,  0.0f, -1.0f,
    -0.5f, -0.5f, -0.5f,   1.0f, 0.0f, 0.0f,   0.0f, 0.0f,  0.0f,  0.0f, -1.0f,
      
    // Front face
    -0.5f, -0.5f,  0.5f,   1.0f, 0.0f, 0.0f,   0.0f, 0.0f,  0.0f,  0.0f,  1.0f,
     0.5f, -0.5f,  0.5f,   0.0f, 1.0f, 0.0f,   1.0f, 0.0f,  0.0f,  0.0f,  1.0f,
     0.5f,  0.5f,  0.5f,   0.0f, 0.0f, 1.0f,   1.0f, 1.0f,  0.0f,  0.0f,  1.0f,

     0.5f,  0.5f,  0.5f,   0.0f, 0.0f, 1.0f,   1.0f, 1.0f,  0.0f,  0.0f,  1.0f,
    -0.5f,  0.5f,  0.5f,   1.0f, 1.0f, 0.0f,   0.0f, 1.0f,  0.0f,  0.0f,  1.0f,
    -0.5f, -0.5f,  0.5f,   1.0f, 0.0f, 0.0f,   0.0f, 0.0f,  0.0f,  0.0f,  1.0f,

    // Left face
    -0.5f,  0.5f,  0.5f,   1.0f, 0.0f, 0.0f,   1.0f, 0.0f,  -1.0f,  0.0f,  0.0f,
    -0.5f,  0.5f, -0.5f,   0.0f, 1.0f, 0.0f,   1.0f, 1.0f,  -1.0f,  0.0f,  0.0f,
    -0.5f, -0.5f, -0.5f,   0.0f, 0.0f, 1.0f,   0.0f, 1.0f,  -1.0f,  0.0f,  0.0f,

    -0.5f, -0.5f, -0.5f,   0.0f, 0.0f, 1.0f,   0.0f, 1.0f,  -1.0f,  0.0f,  0.0f,
    -0.5f, -0.5f,  0.5f,   1.0f, 1.0f, 0.0f,   0.0f, 0.0f,  -1.0f,  0.0f,  0.0f,
    -0.5f,  0.5f,  0.5f,   1.0f, 0.0f, 0.0f,   1.0f, 0.0f,  -1.0f,  0.0f,  0.0f,

    // Right face
     0.5f,  0.5f,  0.5f,   1.0f, 0.0f, 0.0f,   1.0f, 0.0f,  1.0f,  0.0f,  0.0f,
     0.5f,  0.5f, -0.5f,   0.0f, 1.0f, 0.0f,   1.0f, 1.0f,  1.0f,  0.0f,  0.0f,
     0.5f, -0.5f, -0.5f,   0.0f, 0.0f, 1.0f,   0.0f, 1.0f,  1.0f,  0.0f,  0.0f,

     0.5f, -0.5f, -0.5f,   0.0f, 0.0f, 1.0f,   0.0f, 1.0f,  1.0f,  0.0f,  0.0f,
     0.5f, -0.5f,  0.5f,   1.0f, 1.0f, 0.0f,   0.0f, 0.0f,  1.0f,  0.0f,  0.0f,
     0.5f,  0.5f,  0.5f,   1.0f, 0.0f, 0.0f,   1.0f, 0.0f,  1.0f,  0.0f,  0.0f,

    // Bottom face
    -0.5f, -0.5f, -0.5f,   1.0f, 0.0f, 0.0f,   0.0f, 1.0f,  0.0f, -1.0f,  0.0f,
     0.5f, -0.5f, -0.5f,   0.0f, 1.0f, 0.0f,   1.0f, 1.0f,  0.0f, -1.0f,  0.0f,
     0.5f, -0.5f,  0.5f,   0.0f, 0.0f, 1.0f,   1.0f, 0.0f,  0.0f, -1.0f,  0.0f,

     0.5f, -0.5f,  0.5f,   0.0f, 0.0f, 1.0f,   1.0f, 0.0f,  0.0f, -1.0f,  0.0f,
    -0.5f, -0.5f,  0.5f,   1.0f, 1.0f, 0.0f,   0.0f, 0.0f,  0.0f, -1.0f,  0.0f,
    -0.5f, -0.5f, -0.5f,   1.0f, 0.0f, 0.0f,   0.0f, 1.0f,  0.0f, -1.0f,  0.0f,

    // Top face
    -0.5f,  0.5f, -0.5f,   1.0f, 0.0f, 0.0f,   0.0f, 1.0f,  0.0f,  1.0f,  0.0f,
     0.5f,  0.5f, -0.5f,   0.0f, 1.0f, 0.0f,   1.0f, 1.0f,  0.0f,  1.0f,  0.0f,
     0.5f,  0.5f,  0.5f,   0.0f, 0.0f, 1.0f,   1.0f, 0.0f,  0.0f,  1.0f,  0.0f,

     0.5f,  0.5f,  0.5f,   0.0f, 0.0f, 1.0f,   1.0f, 0.0f,  0.0f,  1.0f,  0.0f,
    -0.5f,  0.5f,  0.5f,   1.0f, 1.0f, 0.0f,   0.0f, 0.0f,  0.0f,  1.0f,  0.0f,
    -0.5f,  0.5f, -0.5f,   1.0f, 0.0f, 0.0f,   0.0f, 1.0f,  0.0f,  1.0f,  0.0f,
    };

    glm::vec3 cubePositions[] = {
    glm::vec3( 0.0f,  0.0f,  0.0f), 
    glm::vec3( 2.0f,  5.0f, -15.0f), 
    glm::vec3(-1.5f, -2.2f, -2.5f),  
    glm::vec3(-3.8f, -2.0f, -12.3f),  
    glm::vec3( 2.4f, -0.4f, -3.5f),  
    glm::vec3(-1.7f,  3.0f, -7.5f),  
    glm::vec3( 1.3f, -2.0f, -2.5f),  
    glm::vec3( 1.5f,  2.0f, -2.5f), 
    glm::vec3( 1.5f,  0.2f, -1.5f), 
    glm::vec3(-1.3f,  1.0f, -1.5f)  
};

glm::vec3 testCubePositions[] = {
        glm::vec3( 0.0f,  0.0f,  0.0f),
        glm::vec3( 2.0f,  5.0f, -15.0f),
        glm::vec3(-1.5f, -2.2f, -2.5f),
        glm::vec3(-3.8f, -2.0f, -12.3f),
        glm::vec3( 2.4f, -0.4f, -3.5f),
        glm::vec3(-1.7f,  3.0f, -7.5f),
        glm::vec3( 1.3f, -2.0f, -2.5f),
        glm::vec3( 1.5f,  2.0f, -2.5f),
        glm::vec3( 1.5f,  0.2f, -1.5f),
        glm::vec3(-1.3f,  1.0f, -1.5f)
};

    // positions of the point lights
    glm::vec3 pointLightPositions[] = {
        glm::vec3( 0.7f,  0.2f,  2.0f),
        glm::vec3( 2.3f, -3.3f, -4.0f),
        glm::vec3(-4.0f,  2.0f, -12.0f),
        glm::vec3( 0.0f,  0.0f, -3.0f)
    };


    glm::vec3 trigPosition = glm::vec3(2.0f, 1.0f, -3.0f);
    glm::vec3 testCubePos = glm::vec3(0.8f, 1.0f, 1.2f);


    unsigned int indRGBTriangle[] = {  // note that we start from 0!
        0, 1, 3,   // first triangle
        1, 2, 3    // second triangle
    };

    float vertColorChangeTriangle[] = {
     // second triangle pos 
        -0.5f, 0.0f, 0.0f, //bott left
        0.0, 0.5f, 0.0f,   // top
        0.0, 0.0, 0.0,     // bott right
    };




    unsigned int RGBTrigVBO, RGBTrigVAO, RGBTrigEBO;
    unsigned int ColorChangeTriangleVBO, ColorChangeTriangleVAO, ColorChangeTriangleEBO;

    // creating VAO VBO EBO for trinagle1
    glGenVertexArrays(1, &RGBTrigVAO);
    glGenBuffers(1, &RGBTrigVBO);
    glGenBuffers(1, &RGBTrigEBO);
    // bind the Vertex Array Object first, then bind and set vertex buffer(s), and then configure vertex attributes(s).
    glBindVertexArray(RGBTrigVAO);
    
    glBindBuffer(GL_ARRAY_BUFFER, RGBTrigVBO); 
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertRGBTriangle), vertRGBTriangle, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, RGBTrigEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indRGBTriangle), indRGBTriangle, GL_STATIC_DRAW);


    //poss attrib
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // color attribute
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    //texture coord attribuite
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);


    // note that this is allowed, the call to glVertexAttribPointer registered VBO as the vertex attribute's bound vertex buffer object so afterwards we can safely unbind
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    // You can unbind the VAO afterwards so other VAO calls won't accidentally modify this VAO, but this rarely happens. Modifying other
    // VAOs requires a call to glBindVertexArray anyways so we generally don't unbind VAOs (nor VBOs) when it's not directly necessary.
    glBindVertexArray(0);



    //creatinf a VAO for the light source cube
    //----------------
    unsigned int LightSourceVAO;
    glGenVertexArrays(1, &LightSourceVAO);

    //bind the vertex array first tthen bind and set vertex buffers(s) and after configure vertex attrb
    glBindVertexArray(LightSourceVAO);

    // we only need to bind to the VBO (to link it with glVertexAttribPointer), no need to fill it; the VBO's data already contains all we need (it's already bound, but we do it again for educational purposes)
    glBindBuffer(GL_ARRAY_BUFFER, RGBTrigVBO);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);


    //creating a test cube to test the light on
    //------------------------------------------- 
    unsigned int TestCubeVAO;
    glGenVertexArrays(1, &TestCubeVAO);

    //bind the vertex array first thern set vertex data
    glBindVertexArray(TestCubeVAO);
    //bind the VBO only no need to fill data as we already have the data from RGBTriangle
    glBindBuffer(GL_ARRAY_BUFFER, RGBTrigVBO);

    //show how to read the cube position
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    //show how to read the cube normal data
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(8 * sizeof(float)));
    glEnableVertexAttribArray(1);
    //texCoords attrb
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);



    //creating VAO VBO EBO for trinagle2
    glGenVertexArrays(1, &ColorChangeTriangleVAO);
    glGenBuffers(1, &ColorChangeTriangleVBO);
    glGenBuffers(1, &ColorChangeTriangleEBO);

    // bind the Vertex Array Object first, then bind and set vertex buffer(s), and then configure vertex attributes(s).
    glBindVertexArray(ColorChangeTriangleVAO);

    //setting up VBO 
    glBindBuffer(GL_ARRAY_BUFFER, ColorChangeTriangleVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertColorChangeTriangle), vertColorChangeTriangle, GL_STATIC_DRAW);

    //setting up EBO
    //glBindBuffer(GL_ARRAY_BUFFER, EBO);
    //glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indTriangle2), indTriangle2, GL_STATIC_DRAW);

    //setting up how to read vertex data for triangle 2
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);


    // You can unbind the VAO afterwards so other VAO calls won't accidentally modify this VAO, but this rarely happens. Modifying other
    // VAOs requires a call to glBindVertexArray anyways so we generally don't unbind VAOs (nor VBOs) when it's not directly necessary.
    glBindVertexArray(0);



    //load and create a texture
    //----------------------------------------
    unsigned int seriiTexture = loadTexture("textures/wood.jpeg");


    // load textures (we now use a utility function to keep the code more organized)
    // -----------------------------------------------------------------------------
    unsigned int diffuseMap = loadTexture("textures/container2.png");
    unsigned int specularMap = loadTexture("textures/container2_specular.png");

    //load and create the second texture
    //--------------------------------------
    unsigned int likeFace = loadTexture("textures/octo.jpg");

    



    // tell opengl for each sampler to which texture unit it belongs to (only has to be done once)
    // -------------------------------------------------------------------------------------------
    rgbTriangle.use(); // don't forget to activate/use the shader before setting uniforms!
    // either set it manually like so:
    glUniform1i(glGetUniformLocation(rgbTriangle.ID, "seriiTexture"), 0);
    // or set it via the texture class
    rgbTriangle.setInt("likeFace", 1);

    lightningShader.use();
    // each sampler for a texture for the testCube
    lightningShader.setInt("material.diffuse", 0);
    lightningShader.setInt("material.specular", 1);







    // uncomment this call to draw in wireframe polygons.
    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);


    //toogle to switch barckground light
    // bool toggle = false;

        // //create a transformation
        // glm::vec4 vec(1.0f, 0.0f, 0.0f, 1.0f);
        // glm::mat4 trans = glm::mat4(1.0f);
        // trans = glm::rotate(trans, glm::radians(90.0f), glm::vec3(0.0, 0.0, 1.0));
        // vec = trans * vec;


    // render loop
    // -----------
    while (!glfwWindowShouldClose(window))
    {

        // per frame logic
        //-----------------
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;


        // input
        // -----
        processInput(window);


        //rendering commands
        // glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);



        //define the projection matrix
        glm::mat4 projection = glm::mat4(1.0f);
        projection = glm::perspective(glm::radians(camera.Zoom), float(SCR_WIDTH) / float(SCR_HEIGHT), 0.01f, 100.0f);

        // camera/view transformation
        //useing a matrix to set up the view camera
        glm::mat4 view = glm::mat4(1.0f);
        view = camera.GetViewMatrix();


        // bind textures on corresponding texture units
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, seriiTexture);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, likeFace);

        // bind diffuse map
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, diffuseMap);

        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, specularMap);


        //variables to time and change
        float timeV = glfwGetTime();
        float changeV = (timeV) / 2.0f + 0.5f;
        float changeV2 = sin(timeV) / 2.0f + 0.5f;


        // be sure to activate shader when setting uniforms/drawing objects
        lightningShader.use();
        lightningShader.setVec3("viewPos", camera.Position);
        lightningShader.setFloat("material.shininess", 32.0f);

        //settigg the uniform for a view
        lightningShader.setMat4("view", view);
        //setting the uniform for the projection
        lightningShader.setMat4("projection", projection);

        /*
           Here we set all the uniforms for the 5/6 types of lights we have. We have to set them manually and index 
           the proper PointLight struct in the array to set each uniform variable. This can be done more code-friendly
           by defining light types as classes and set their values in there, or by using a more efficient uniform approach
           by using 'Uniform buffer objects', but that is something we'll discuss in the 'Advanced GLSL' tutorial.
        */
        // directional light
        lightningShader.setVec3("dirLight.direction", -0.2f, -1.0f, -0.3f);
        lightningShader.setVec3("dirLight.ambient", 0.05f, 0.05f, 0.05f);
        lightningShader.setVec3("dirLight.diffuse", 0.4f, 0.4f, 0.4f);
        lightningShader.setVec3("dirLight.specular", 0.5f, 0.5f, 0.5f);
        // Point lights
        for (int i = 0; i < 4; i++)
        {
            std::string number = std::to_string(i);
            std::string prefix = "pointLights[" + number + "].";

            lightningShader.setVec3(prefix + "position", pointLightPositions[i]);
            lightningShader.setVec3(prefix + "ambient", 0.05f, 0.05f, 0.05f);
            lightningShader.setVec3(prefix + "diffuse", 0.8f, 0.8f, 0.8f);
            lightningShader.setVec3(prefix + "specular", 1.0f, 1.0f, 1.0f);

            lightningShader.setFloat(prefix + "constant", 1.0f);
            lightningShader.setFloat(prefix + "linear", 0.09f);
            lightningShader.setFloat(prefix + "quadratic", 0.032f);
        }
        // spotLight
        lightningShader.setVec3("spotLight.position", camera.Position);
        lightningShader.setVec3("spotLight.direction", camera.Front);
        lightningShader.setVec3("spotLight.ambient", 0.0f, 0.0f, 0.0f);
        lightningShader.setVec3("spotLight.diffuse", 1.0f, 1.0f, 1.0f);
        lightningShader.setVec3("spotLight.specular", 1.0f, 1.0f, 1.0f);
        lightningShader.setFloat("spotLight.constant", 1.0f);
        lightningShader.setFloat("spotLight.linear", 0.09f);
        lightningShader.setFloat("spotLight.quadratic", 0.032f);
        lightningShader.setFloat("spotLight.cutOff", glm::cos(glm::radians(12.5f)));
        lightningShader.setFloat("spotLight.outerCutOff", glm::cos(glm::radians(15.0f)));  




// //setting up the cube that rotates
// //----------------------------------------------------------------------------
//         //glUseProgram(rgbTriangle);
//         rgbTriangle.use();
//         // seting the uniform for a view
//         rgbTriangle.setMat4("view", view);
//         //setting the uniform for the projection
//         rgbTriangle.setMat4("projection", projection);

//         glBindVertexArray(RGBTrigVAO);
//         for (unsigned int i = 0; i < 10; i++) {
//              //rotating and setting the model using a matrix for it
//             glm::mat4 model = glm::mat4(1.0f);
//             model = glm::translate(model, cubePositions[i]);
//             float angle = 20.0f * i;
//             model = glm::rotate(model, (float)glfwGetTime() * glm::radians(angle), glm::vec3(changeV, 0.0f, 0.0f));
//             model = glm::scale(model, glm::vec3(changeV2, 1.0f, 1.0f));
//             rgbTriangle.setMat4("model", model);

//            //glDrawArrays(GL_TRIANGLES, 0, 36);
//         }

        
//         // glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
//         glBindVertexArray(0);


// //setting up the changingcolorTrigangles
// //----------------------------------------------------------------------------
//         changingColorTriangle.use();

//         // seting the uniform for a view
//         changingColorTriangle.setMat4("view", view);
//         //setting the uniform for the projection
//         changingColorTriangle.setMat4("projection", projection);

//         glm::mat4 model1 = glm::mat4(1.0f);
//         model1 = glm::translate(model1, trigPosition);
//         model1 = glm::rotate(model1, (float)glfwGetTime(), glm::vec3(changeV, 0.0f, 0.0f));
//         changingColorTriangle.setMat4("model1", model1);

//         float timeValue = glfwGetTime();
//         float greenValue = sin(timeValue) / 2.0f + 0.5f;
//         int vertexColorLocation = glGetUniformLocation(changingColorTriangle.ID, "ourColor");
//         glUniform4f(vertexColorLocation, 0.0f, greenValue, 0.0f, 1.0f);

//         float offset = 0.0f;
//         changingColorTriangle.setFloat("xOffset", offset);


//         glBindVertexArray(ColorChangeTriangleVAO);
//         glDrawArrays(GL_TRIANGLES, 0, 3);
//         glBindVertexArray(0);



//setting up the cube to test light on
//----------------------------------------------------------------------------
        // use shader program to render the test cube
        lightningShader.use();

        glBindVertexArray(TestCubeVAO); 
        for(unsigned int i = 0; i < 10; i++)
        {
            //setting the model for the light source
            glm::mat4 testCubeModel = glm::mat4(1.0f);
            testCubeModel = glm::translate(testCubeModel, testCubePositions[i]);
            float angle = 20.0f * i;
            testCubeModel = glm::rotate(testCubeModel, glm::radians(angle), glm::vec3(1.0f, 0.3f, 0.5f));
            testCubeModel = glm::scale(testCubeModel, glm::vec3(0.4f));
            lightningShader.setMat4("model", testCubeModel); 

            //draw the cube
            glDrawArrays(GL_TRIANGLES, 0, 36);

        }

        glBindVertexArray(0);


//setting up the lightsource object
//----------------------------------------------------------------------------
        //use the shader program for the light object
        lightSource.use();


        glm::vec3 lightColor(1.0f, 1.0f, 1.0f);

        //setup the shader unifrom attrb for obj color and light color
        lightSource.setVec3("objectColor", 1.0f, 0.5f, 0.31f);
        lightSource.setVec3("lightColor",  lightColor); 

        //settigg the uniform for a view
        lightSource.setMat4("view", view);
        //setting the uniform for the projection
        lightSource.setMat4("projection", projection);

    
        //varieble to sue to make the lightsource move around
        // float time = glfwGetTime() / 2;
        // float radius = 2.0f;

        // glm::vec3 movingLightPos(
        //     cos(time) * radius,  // X position
        //     cos(time) * radius * 1.5,                // Keep height fixed
        //     sin(time) * radius   // Z position
        // );
        
        glBindVertexArray(LightSourceVAO);
        for(unsigned int i = 0; i < 4; i++)
        {
        //setting the model for the light source
            glm::mat4 lightSourceModel = glm::mat4(1.0f);
            lightSourceModel = glm::translate(lightSourceModel, pointLightPositions[i]);
            lightSourceModel = glm::scale(lightSourceModel, glm::vec3(0.2f));
            lightSource.setMat4("lightSourceModel", lightSourceModel);

            //draw the cube
            glDrawArrays(GL_TRIANGLES, 0, 36);
        }
        glBindVertexArray(0);





        // glfw: swap buffers and poll IO events (keys pressed/released, mouse moved etc.)
        // -------------------------------------------------------------------------------
        glfwSwapBuffers(window);
        glfwPollEvents();
    }



    // glfw: terminate, clearing all previously allocated GLFW resources.
    // ------------------------------------------------------------------
    glfwTerminate();
    return 0;
}






// process all input: query GLFW whether relevant keys are pressed/released this frame and react accordingly
// ---------------------------------------------------------------------------------------------------------
void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    //sprint feature when pressing leftshift camera speed increases by 10.0f
    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
        camera.SprintCameraSpeed();
    } else {
        camera.CameraSpeed();
    }

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        camera.ProcessKeyboard(FORWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        camera.ProcessKeyboard(BACKWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        camera.ProcessKeyboard(RIGHT, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        camera.ProcessKeyboard(LEFT, deltaTime);
}


void mouse_callback(GLFWwindow* window, double xposIn, double yposIn)
{
    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);

    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos; // reversed since y-coordinates go from bottom to top

    lastX = xpos;
    lastY = ypos;

    camera.ProcessMouseMovement(xoffset, yoffset);
}  


void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    camera.ProcessMouseScroll(static_cast<float>(yoffset));
}


// glfw: wphenever the window size changed (by OS or user resize) this callback function executes
// ---------------------------------------------------------------------------------------------
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    // make sure the viewport matches the new window dimensions; note that width and 
    // height will be significantly larger than specified on retina displays.
    glViewport(0, 0, width, height);
}


unsigned int loadTexture(char const * path)
{
    unsigned int textureID;
    glGenTextures(1, &textureID);
    
    int width, height, nrComponents;
    unsigned char *data = stbi_load(path, &width, &height, &nrComponents, 0);
    if (data)
    {
        GLenum format;
        if (nrComponents == 1)
            format = GL_RED;
        else if (nrComponents == 3)
            format = GL_RGB;
        else if (nrComponents == 4)
            format = GL_RGBA;

        glBindTexture(GL_TEXTURE_2D, textureID);
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        stbi_image_free(data);
    }
    else
    {
        std::cout << "Texture failed to load at path: " << path << std::endl;
        stbi_image_free(data);
    }

    return textureID;
}
