#include <string>
#define GLEW_STATIC
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "Shader.h"
#include "Camera.h"
#include "Model.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "SOIL2/SOIL2.h"
#include <Windows.h>

#pragma comment(lib, "winmm.lib")

const GLuint WIDTH = 1600, HEIGHT = 1200;
int SCREEN_WIDTH, SCREEN_HEIGHT;
bool flag1 = false, flag2 = false, flag3 = false, flag4 = false, flag5 = false, flag6 = false, flag7 = false;

void KeyCallback( GLFWwindow *window, int key, int scancode, int action, int mode );
void MouseCallback( GLFWwindow *window, double xPos, double yPos );
void DoMovement( );
glm::vec3 lightPos(-10.0f, 20.0f, 20.0f);
Camera camera( glm::vec3( 0.0f, 3.0f, 20.0f ) );
bool keys[1024];
GLfloat lastX = 400, lastY = 300;
bool firstMouse = true;

GLfloat deltaTime = 0.0f;
GLfloat lastFrame = 0.0f;

int main( )
{
    glfwInit( );
    double start_time = glfwGetTime();
    glfwWindowHint( GLFW_CONTEXT_VERSION_MAJOR, 3 );
    glfwWindowHint( GLFW_CONTEXT_VERSION_MINOR, 3 );
    glfwWindowHint( GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE );
    glfwWindowHint( GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE );
    glfwWindowHint( GLFW_RESIZABLE, GL_FALSE );
    
    GLFWwindow *window = glfwCreateWindow( WIDTH, HEIGHT, "Chistmas", nullptr, nullptr );
    
    if ( nullptr == window )
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate( );
        
        return EXIT_FAILURE;
    }
    
    glfwMakeContextCurrent( window );
    
    glfwGetFramebufferSize( window, &SCREEN_WIDTH, &SCREEN_HEIGHT );
    
    glfwSetKeyCallback( window, KeyCallback );
    glfwSetCursorPosCallback( window, MouseCallback );
    
    glfwSetInputMode( window, GLFW_CURSOR, GLFW_CURSOR_DISABLED );
    
    glewExperimental = GL_TRUE;
    if ( GLEW_OK != glewInit( ) )
    {
        std::cout << "Failed to initialize GLEW" << std::endl;
        return EXIT_FAILURE;
    }
    
    glViewport( 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT );
    
    glEnable( GL_DEPTH_TEST );
    
    Shader shader( "res/shaders/modelLoading.vs", "res/shaders/modelLoading.frag" );
    Shader lightingShader( "res/shaders/lighting.vs", "res/shaders/lighting.frag" );

    lightingShader.Use();
    glUniform1i(glGetUniformLocation(lightingShader.Program, "material.diffuse"), 0);
    glUniform1i(glGetUniformLocation(lightingShader.Program, "material.specular"), 1);
    glm::vec3 pointLightPositions[] = {
        glm::vec3(-10.0f,  20.0f,  20.0f)
    };

    Model santa("res/models/Santa.obj");
    Model tree("res/models/Low Poly Pine.obj");
    Model hat("res/models/Gorro_navidad.obj");
    Model presents("res/models/XMasPresentBox.obj");
    Model snow("res/models/snow_1_2.obj");
    Model sled("res/models/Sleigh.unity_6.obj");
    Model olaf("res/models/olaf.obj");
    Model balls("res/models/CristmassBall.obj");
    Model snowflake("res/models/Snowflake.obj");
    Model box("res/models/lovebox.obj");
        
    glm::mat4 projection = glm::perspective( camera.GetZoom( ), ( float )SCREEN_WIDTH/( float )SCREEN_HEIGHT, 0.1f, 100.0f );

    float xrhat = 8.0, yrhat = 1.8, xfhat = -3.7, yfhat = 12.0;
    float xrb1 = 11.0, yrb1 = 1.8, zrb1 = 0.0, xfb1 = -3.8, yfb1 = 3.6, zfb1 = 2.4;
    float xrb2 = 11.0, yrb2 = 1.8, zrb2 = 0.0, xfb2 = -3.8, yfb2 = 6.4, zfb2 = 1.5;
    float xrs1 = 13.0, yrs1 = 1.8, zrs1 = 0.0, xfs1 = -4.2, yfs1 = 7.7, zfs1 = 1.0;
    float xrs2 = 13.0, yrs2 = 1.8, zrs2 = 0.0, xfs2 = -3.6, yfs2 = 9.2, zfs2 = 0.7;
    float xrs3 = 13.0, yrs3 = 1.8, zrs3 = 0.0, xfs3 = -3.0, yfs3 = 5.2, zfs3 = 1.6;
    float xrs4 = 13.0, yrs4 = 1.8, zrs4 = 0.0, xfs4 = -4.9, yfs4 = 3.4, zfs4 = 2.4;
    float rotation = 0;

    // Загрузка аудиофайла
    PlaySoundA("JingleBellRock-BobbyHelms.wav", nullptr, SND_ASYNC);
    while( !glfwWindowShouldClose( window ) )
    {
        double elapsed = glfwGetTime() - start_time;
        rotation = (float)elapsed / 2;
        GLfloat currentFrame = glfwGetTime( );
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;
        
        glfwPollEvents( );
        DoMovement( );
        
        glClearColor( 0.0f, 0.96f, 1.0f, 1.0f );
        glClear( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );
        
        lightingShader.Use( );
        
        glm::mat4 view = camera.GetViewMatrix( );
        glUniformMatrix4fv( glGetUniformLocation( lightingShader.Program, "projection" ), 1, GL_FALSE, glm::value_ptr( projection ) );
        glUniformMatrix4fv( glGetUniformLocation( lightingShader.Program, "view" ), 1, GL_FALSE, glm::value_ptr( view ) );

        shader.Use();

        glUniformMatrix4fv(glGetUniformLocation(shader.Program, "projection"), 1, GL_FALSE, glm::value_ptr(projection));
        glUniformMatrix4fv(glGetUniformLocation(shader.Program, "view"), 1, GL_FALSE, glm::value_ptr(view));


        lightingShader.Use();
        GLint viewPosLoc = glGetUniformLocation(lightingShader.Program, "viewPos");
        glUniform3f(viewPosLoc, camera.GetPosition().x, camera.GetPosition().y, camera.GetPosition().z);
        glUniform1f(glGetUniformLocation(lightingShader.Program, "material.shininess"), 32.0f);



        glUniform3f(glGetUniformLocation(lightingShader.Program, "dirLight.direction"), 10.0f, -5.0f, -10.0f);
        glUniform3f(glGetUniformLocation(lightingShader.Program, "dirLight.ambient"), 0.4f, 0.4f, 0.4f);
        glUniform3f(glGetUniformLocation(lightingShader.Program, "dirLight.diffuse"), 0.8f, 0.8f, 0.8f);
        glUniform3f(glGetUniformLocation(lightingShader.Program, "dirLight.specular"), 1.0f, 1.0f, 1.0f);

        glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[0].position"), pointLightPositions[0].x, pointLightPositions[0].y, pointLightPositions[0].z);
        glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[0].ambient"), 0.4f, 0.4f, 0.4f);
        glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[0].diffuse"), 0.8f, 0.8f, 0.8f);
        glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[0].specular"), 1.0f, 1.0f, 1.0f);
        glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[0].constant"), 1.0f);
        glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[0].linear"), 0.09f);
        glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[0].quadratic"), 0.032f);


        glUniform3f(glGetUniformLocation(lightingShader.Program, "spotLight.position"), pointLightPositions[0].x, pointLightPositions[0].y, pointLightPositions[0].z);
        glUniform3f(glGetUniformLocation(lightingShader.Program, "spotLight.direction"), 10.0f, -5.0f, -10.0f);
        glUniform3f(glGetUniformLocation(lightingShader.Program, "spotLight.ambient"), 0.4f, 0.4f, 0.4f);
        glUniform3f(glGetUniformLocation(lightingShader.Program, "spotLight.diffuse"), 1.0f, 1.0f, 1.0f);
        glUniform3f(glGetUniformLocation(lightingShader.Program, "spotLight.specular"), 1.0f, 1.0f, 1.0f);
        glUniform1f(glGetUniformLocation(lightingShader.Program, "spotLight.constant"), 1.0f);
        glUniform1f(glGetUniformLocation(lightingShader.Program, "spotLight.linear"), 0.09f);
        glUniform1f(glGetUniformLocation(lightingShader.Program, "spotLight.quadratic"), 0.032f);
        glUniform1f(glGetUniformLocation(lightingShader.Program, "spotLight.cutOff"), glm::cos(glm::radians(12.5f)));
        glUniform1f(glGetUniformLocation(lightingShader.Program, "spotLight.outerCutOff"), glm::cos(glm::radians(15.0f)));


        

        if (flag1 || flag2 || flag3 || flag4 || flag5 || flag6 || flag7)
        {
            if (xrhat >= xfhat)
            {
                xrhat = xrhat - 0.4;
            }
            if (yrhat <= yfhat)
            {
                yrhat = yrhat + 0.4;
            }
            if (xrhat < xfhat && yrhat > yfhat)
            {
                flag1 = false;
            }

            if (xrb1 >= xfb1)
            {
                xrb1 = xrb1 - 0.4;
            }
            if (yrb1 <= yfb1)
            {
                yrb1 = yrb1 + 0.4;
            }
            if (xrb1 < xfb1 && yrb1 > yfb1)
            {
                zrb1 = zfb1;
                flag2 = false;
            }

            if (xrb2 >= xfb2)
            {
                xrb2 = xrb2 - 0.4;
            }
            if (yrb2 <= yfb2)
            {
                yrb2 = yrb2 + 0.4;
            }
            if (xrb2 < xfb2 && yrb2 > yfb2)
            {
                zrb2 = zfb2;
                flag3 = false;
            }

            if (xrs1 >= xfs1)
            {
                xrs1 = xrs1 - 0.4;
            }
            if (yrs1 <= yfs1)
            {
                yrs1 = yrs1 + 0.4;
            }
            if (xrs1 < xfs1 && yrs1 > yfs1)
            {
                zrs1 = zfs1;
                flag4 = false;
            }

            if (xrs2 >= xfs2)
            {
                xrs2 = xrs2 - 0.4;
            }
            if (yrs2 <= yfs2)
            {
                yrs2 = yrs2 + 0.4;
            }
            if (xrs2 < xfs2 && yrs2 > yfs2)
            {
                zrs2 = zfs2;
                flag5 = false;
            }

            if (xrs3 >= xfs3)
            {
                xrs3 = xrs3 - 0.4;
            }
            if (yrs3 <= yfs3)
            {
                yrs3 = yrs3 + 0.4;
            }
            if (xrs3 < xfs3 && yrs3 > yfs3)
            {
                zrs3 = zfs3;
                flag6 = false;
            }

            if (xrs4 >= xfs4)
            {
                xrs4 = xrs4 - 0.4;
            }
            if (yrs4 <= yfs4)
            {
                yrs4 = yrs4 + 0.4;
            }
            if (xrs4 < xfs4 && yrs4 > yfs4)
            {
                zrs4 = zfs4;
                flag7 = false;
            }
        }



        glm::mat4 santa_model = glm::mat4(1.0f);
        santa_model = glm::rotate(santa_model, glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
        santa_model = glm::translate(santa_model, glm::vec3(0.0f, -1.75f, 0.0f));
        santa_model = glm::scale(santa_model, glm::vec3( 0.02f, 0.02f, 0.02f ) );	
        glUniformMatrix4fv( glGetUniformLocation(lightingShader.Program, "model" ), 1, GL_FALSE, glm::value_ptr(santa_model) );
        santa.Draw(lightingShader);


        glm::mat4 tree_model = glm::mat4(1.0f);
        tree_model = glm::translate(tree_model, glm::vec3(-4.0f, 0.0f, 0.0f));	
        tree_model = glm::scale(tree_model, glm::vec3(0.8f, 0.8f, 0.8f));
        glUniformMatrix4fv(glGetUniformLocation(lightingShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(tree_model));
        tree.Draw(lightingShader);

        glm::mat4 balls1_model = glm::mat4(1.0f);
        balls1_model = glm::translate(balls1_model, glm::vec3(xrb1, yrb1, zrb1));
        balls1_model = glm::scale(balls1_model, glm::vec3(0.3f, 0.3f, 0.3f));
        balls1_model = glm::rotate(balls1_model, glm::radians(-90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        balls1_model = glm::rotate(balls1_model, glm::radians(-9.0f), glm::vec3(0.0f, 0.0, 1.0f));
        balls1_model = glm::rotate(balls1_model, glm::radians(45.0f), glm::vec3(0.0f, 0.0f, 1.0f));
        glUniformMatrix4fv(glGetUniformLocation(lightingShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(balls1_model));
        glUniform1f(glGetUniformLocation(lightingShader.Program, "material.shininess"), 120.0f);
        balls.Draw(lightingShader);

        glm::mat4 balls2_model = glm::mat4(1.0f);
        balls2_model = glm::translate(balls2_model, glm::vec3(xrb2, yrb2, zrb2));
        balls2_model = glm::scale(balls2_model, glm::vec3(0.3f, 0.3f, 0.3f));
        balls2_model = glm::rotate(balls2_model, glm::radians(-90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        balls2_model = glm::rotate(balls2_model, glm::radians(-9.0f), glm::vec3(0.0f, 0.0f, 1.0f));
        balls2_model = glm::rotate(balls2_model, glm::radians(25.0f), glm::vec3(0.0f, 0.0f, 1.0f));
        glUniformMatrix4fv(glGetUniformLocation(lightingShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(balls2_model));
        balls.Draw(lightingShader);

        glm::mat4 snowflake_model1 = glm::mat4(1.0f);
        snowflake_model1 = glm::translate(snowflake_model1, glm::vec3(xrs1, yrs1, zrs1));
        snowflake_model1 = glm::scale(snowflake_model1, glm::vec3(0.5f, 0.5f, 0.5f));
        glUniformMatrix4fv(glGetUniformLocation(lightingShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(snowflake_model1));
        snowflake.Draw(lightingShader);

        glm::mat4 snowflake_model2 = glm::mat4(1.0f);
        snowflake_model2 = glm::translate(snowflake_model2, glm::vec3(xrs2, yrs2, zrs2));
        snowflake_model2 = glm::scale(snowflake_model2, glm::vec3(0.5f, 0.5f, 0.5f));
        glUniformMatrix4fv(glGetUniformLocation(lightingShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(snowflake_model2));
        snowflake.Draw(lightingShader);

        glm::mat4 snowflake_model3 = glm::mat4(1.0f);
        snowflake_model3 = glm::translate(snowflake_model3, glm::vec3(xrs3, yrs3, zrs3));
        snowflake_model3 = glm::scale(snowflake_model3, glm::vec3(0.5f, 0.5f, 0.5f));
        glUniformMatrix4fv(glGetUniformLocation(lightingShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(snowflake_model3));
        snowflake.Draw(lightingShader);

        glm::mat4 snowflake_model4 = glm::mat4(1.0f);
        snowflake_model4 = glm::translate(snowflake_model4, glm::vec3(xrs4, yrs4, zrs4));
        snowflake_model4 = glm::scale(snowflake_model4, glm::vec3(0.5f, 0.5f, 0.5f));
        glUniformMatrix4fv(glGetUniformLocation(lightingShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(snowflake_model4));
        snowflake.Draw(lightingShader);

        
        
        glm::mat4 hat_model = glm::mat4(1.0f);
        hat_model = glm::translate(hat_model, glm::vec3(xrhat, yrhat, 0.0f));
        hat_model = glm::scale(hat_model, glm::vec3(0.8f, 0.8f, 0.8f));
        hat_model = glm::rotate(hat_model, glm::radians(-50.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        glUniformMatrix4fv(glGetUniformLocation(lightingShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(hat_model));
        hat.Draw(lightingShader);

        glm::mat4 box1_model = glm::mat4(1.0f);
        box1_model = glm::translate(box1_model, glm::vec3(6.8f, 0.0f, 0.5f));
        box1_model = glm::rotate(box1_model, glm::radians(-80.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        glUniformMatrix4fv(glGetUniformLocation(lightingShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(box1_model));
        box.Draw(lightingShader);

        glm::mat4 box2_model = glm::mat4(1.0f);
        box2_model = glm::translate(box2_model, glm::vec3(11.0f, 0.0f, 0.0f));
        box2_model = glm::rotate(box2_model, glm::radians(-100.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        box2_model = glm::scale(box2_model, glm::vec3(1.0f, 1.0f, 1.5f));
        glUniformMatrix4fv(glGetUniformLocation(lightingShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(box2_model));
        box.Draw(lightingShader);
        

        glm::mat4 presents_model = glm::mat4(1.0f);
        presents_model = glm::translate(presents_model, glm::vec3(-4.0, 0.0, 3.0));	
        presents_model = glm::scale(presents_model, glm::vec3(0.7f, 0.7f, 0.7f));
        presents_model = glm::rotate(presents_model, glm::radians(-90.0f), glm::vec3(0.0, 1.0, 0.0));
        glUniformMatrix4fv(glGetUniformLocation(lightingShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(presents_model));
        presents.Draw(lightingShader);


        shader.Use();
        glm::mat4 snow_model = glm::mat4(1.0f);
        snow_model = glm::scale(snow_model, glm::vec3(6.0f, 1.0f, 6.0f));
        snow_model = glm::rotate(snow_model, glm::radians(-4.0f), glm::vec3(0.0, 0.0, 1.0));
        glUniformMatrix4fv(glGetUniformLocation(shader.Program, "model"), 1, GL_FALSE, glm::value_ptr(snow_model));
        snow.Draw(shader);


        lightingShader.Use();
        glm::mat4 sled_model = glm::mat4(1.0f);
        sled_model = glm::scale(sled_model, glm::vec3(0.7f, 0.7f, 0.7f));
        sled_model = glm::rotate(sled_model, -rotation, glm::vec3(0.0, 1.0, 0.0));
        sled_model = glm::translate(sled_model, glm::vec3(0.0, 0.2, 20.0));	
        glUniformMatrix4fv(glGetUniformLocation(lightingShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(sled_model));
        sled.Draw(lightingShader);

        glm::mat4 olaf_model = glm::mat4(1.0f);
        olaf_model = glm::scale(olaf_model, glm::vec3(0.7f, 0.7f, 0.7f));
        olaf_model = glm::rotate(olaf_model, -rotation, glm::vec3(0.0, 1.0, 0.0));
        olaf_model = glm::translate(olaf_model, glm::vec3(-1.0, 1.5, 20.0));
        olaf_model = glm::rotate(olaf_model, glm::radians(-90.0f), glm::vec3(0.0, 0.0, 1.0));
        olaf_model = glm::rotate(olaf_model, glm::radians(-90.0f), glm::vec3(0.0, 1.0, 0.0));
        glUniformMatrix4fv(glGetUniformLocation(lightingShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(olaf_model));
        olaf.Draw(lightingShader);


        glfwSwapBuffers( window );
    }
    
    glfwTerminate( );
    return 0;
}

void DoMovement( )
{
    if ( keys[GLFW_KEY_W] || keys[GLFW_KEY_UP] )
    {
        camera.ProcessKeyboard( FORWARD, deltaTime );
    }
    
    if ( keys[GLFW_KEY_S] || keys[GLFW_KEY_DOWN] )
    {
        camera.ProcessKeyboard( BACKWARD, deltaTime );
    }
    
    if ( keys[GLFW_KEY_A] || keys[GLFW_KEY_LEFT] )
    {
        camera.ProcessKeyboard( LEFT, deltaTime );
    }
    
    if ( keys[GLFW_KEY_D] || keys[GLFW_KEY_RIGHT] )
    {
        camera.ProcessKeyboard( RIGHT, deltaTime );
    }
}

void KeyCallback( GLFWwindow *window, int key, int scancode, int action, int mode )
{
    if ( GLFW_KEY_ESCAPE == key && GLFW_PRESS == action )
    {
        glfwSetWindowShouldClose(window, GL_TRUE);
    }
    
    if ( key >= 0 && key < 1024 )
    {
        if ( action == GLFW_PRESS )
        {
            keys[key] = true;
        }
        else if ( action == GLFW_RELEASE )
        {
            keys[key] = false;
        }
    }

    if (GLFW_KEY_SPACE == key && GLFW_PRESS == action )
    {
        flag1 = true;
        flag2 = true;
        flag3 = true;
        flag4 = true;
        flag5 = true;
        flag6 = true;
        flag7 = true;
    }
}

void MouseCallback( GLFWwindow *window, double xPos, double yPos )
{
    if ( firstMouse )
    {
        lastX = xPos;
        lastY = yPos;
        firstMouse = false;
    }
    
    GLfloat xOffset = xPos - lastX;
    GLfloat yOffset = lastY - yPos;  
    
    lastX = xPos;
    lastY = yPos;
    
    camera.ProcessMouseMovement( xOffset, yOffset );
}

