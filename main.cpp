#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>

struct state{
    float r = 0.0f;
    float g = 0.0f;
    float b = 0.0f;
};

class Engine{
public:
    static void Run(state& color){
        /*---GLFW SETUP---*/
        if(!glfwInit()){
            std::cerr << "GLFW Failed" << std::endl;
            return;
        }
        GLFWwindow* window = glfwCreateWindow(800, 600, "Background Color Changer", NULL, NULL);
        if(!window){
            std::cerr << "Window Creation Failed" << std::endl;
            return;
        }
        glfwMakeContextCurrent(window);
        glfwSetWindowUserPointer(window, &color);
        /*---GLEW---*/
        glewExperimental = GL_TRUE;
        if(glewInit() != GLEW_OK){
            std::cerr << "GLEW Failed" << std::endl;
            return;
        }

        //Color
        glClearColor(color.r, color.g, color.b, 1.0f);

        // set mouse callback only per frame
        glfwSetMouseButtonCallback(window, FuncMouseEvents);

        //Rendering Loop
        while(!glfwWindowShouldClose(window)){
            glClearColor(color.r, color.g, color.b, 1.0);
            glClear(GL_COLOR_BUFFER_BIT);

            Engine::FuncKeyEvents(window, color);

            glfwSwapBuffers(window);
            glfwPollEvents();
        }

        glfwTerminate();
    }
private:
    static void FuncKeyEvents(GLFWwindow* window, state& color){
        //Color per key
        if(glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS) color.r = 1.0f;
        if(glfwGetKey(window, GLFW_KEY_G) == GLFW_PRESS) color.g = 1.0f;
        if(glfwGetKey(window, GLFW_KEY_B) == GLFW_PRESS) color.b = 1.0f;

        //Removing Keys
        if(glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS) color.r = 0.0f;
        if(glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS) color.g = 0.0f;
        if(glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS) color.b = 0.0f;

        //All Color Removing Key
        if(glfwGetKey(window, GLFW_KEY_BACKSPACE) == GLFW_PRESS){
            color.r=0.0f;
            color.g=0.0f;
            color.b=0.0f;
        };

        //All Color Adding Key
        if(glfwGetKey(window, GLFW_KEY_ENTER) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS ){
            color.r=1.0f;
            color.g=1.0f;
            color.b=1.0f;
        };
        
        //Specific Keys
        if(glfwGetKey(window, GLFW_KEY_L) == GLFW_PRESS){
            color.r=0.827f;
            color.g=0.827f;
            color.b=0.827f;
        };
        if(glfwGetKey(window, GLFW_KEY_O) == GLFW_PRESS){
            color.r=1.0f;
            color.g=0.627f;
            color.b=0.0f;
        };
    }
    static void FuncMouseEvents(GLFWwindow* window, int button, int action, int mod){
        state* color = static_cast<state*>( glfwGetWindowUserPointer(window) );

        if(button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS){
            color->r = 1.0f;
            color->g = 0.0f;
            color->b = 0.0f;
        }
        if(button == GLFW_MOUSE_BUTTON_MIDDLE && action == GLFW_PRESS){
            color->r = 0.0f;
            color->g = 1.0f;
            color->b = 0.0f;
        }
        if(button == GLFW_MOUSE_BUTTON_RIGHT && action == GLFW_PRESS){
            color->r = 0.0f;
            color->g = 0.0f;
            color->b = 1.0f;
        }
    }
};

int main(){
    /*---VARIABLES---*/
    state color;

    Engine::Run(color);

    return 0;
}
