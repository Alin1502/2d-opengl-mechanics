// Include standard headers
#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include <cmath>
// Include GLEW and GLFW
#include "dependente/glew/glew.h"
#include "dependente/glfw/glfw3.h"

// Include GLM
#include "dependente/glm/glm.hpp"
#include "dependente/glm/gtc/matrix_transform.hpp"
#include "dependente/glm/gtc/type_ptr.hpp"

// Include our helper function for loading shaders
#include "shader.hpp"
#define STB_IMAGE_IMPLEMENTATION

// Global variables
GLFWwindow* window;
const int width = 1024, height = 1024;
float scaleX = 1.5f, scaleY = 0.5f, scaleZ = 0;
float scale = 1.0f;
bool bulletVisible = false;
bool square2Visible = true;
bool squareVisible = true;
int hitcount = 3;
int playerhitcount = 0;
glm::vec3 squarePositions(0.0f, 0.0f, 0.0f);
glm::vec3 squarePositions2(0.0f, 0.0f, 0.0f);
glm::vec3 bulletPosition(squarePositions.x, squarePositions.y, squarePositions.z);
glm::vec3 crossposition(0.0f, 0.0f, 0.0f);
bool isJumping = false;
double jumpstart = 0.0;
float initialheight = squarePositions.y;
float velocity = 0.0013f;
const float gravity = -0.00037f;

double timeinair = 0.0;

// keep track of frame timing



glm::vec3 positions[] = {
    glm::vec3(0.74f, -0.32f, 0),
    glm::vec3(0.80f, -0.32f, 0),
    glm::vec3(0.86f, -0.32f, 0),
};

// Callback function for cursor position
void cursor_position_callback(GLFWwindow* window, double xpos, double ypos) {
    std::cout << "The mouse cursor is: " << xpos << " " << ypos << std::endl;
    // TODO Ex 8
    // Don't forget that OpenGL coordinates are between -1,-1 and 1,1
}


// Callback for adjusting viewport when resizing the window
void window_callback(GLFWwindow* window, int new_width, int new_height) {
    glViewport(0, 0, new_width, new_height);
}

// Scroll callback for zooming
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset) {
    scale = scale + yoffset;
    if (scale < 0.1f) scale = 0.1f;
}
bool spacePressed = false;

int main(void) {
    // Initialise GLFW
    if (!glfwInit()) {
        fprintf(stderr, "Failed to initialize GLFW\n");
        (void)getchar();
        return -1;
    }

    // Open a window and create its OpenGL context
    window = glfwCreateWindow(width, height, "Lab 4", NULL, NULL);
    if (window == NULL) {
        fprintf(stderr, "Failed to open GLFW window.");
        (void)getchar();
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);


    // Initialize GLEW
    glewExperimental = true;
    if (glewInit() != GLEW_OK) {
        fprintf(stderr, "Failed to initialize GLEW\n");
        (void)getchar();
        glfwTerminate();
        return -1;
    }

    // Specify the size of the rendering window
    glViewport(0, 0, width, height);

    // Clear framebuffer with dark blue color
    glClearColor(0.0f, 0.0f, 0.4f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    // Use helper function to load shaders
    GLuint programID = LoadShaders("SimpleVertexShader.vertexshader", "SimpleFragmentShader.fragmentshader");

    GLfloat vertices[] = {

        //basically the body
        0.05f, -0.35f, 0.0f,    // top right
        0.05f, -0.45f, 0.0f,   // bottom right
        -0.05f, -0.45f, 0.0f,  // bottom left
        -0.05f, -0.35f, 0.0f,   // top left

        //the hands 
		0.07f, -0.35f, 0.0f,    // even more top right
		0.07f, -0.45f, 0.0f,   // even more bottom right
		-0.07f, -0.35f, 0.0f,   // even more top left
		-0.07f, -0.45f, 0.0f,  // even more bottom left
        //legs
        -0.05f, -0.5f, 0.0f,  // left leg most left 8
		-0.03f, -0.5f, 0.0f, // left leg most right 9
		0.03f,  -0.5f, 0.0f, // right leg most left 10
        0.05f, -0.5f, 0.0f, // right leg most right 11

        // basically between legs part
         0.03f, -0.45f, 0.0f, //12 right
         -0.03f, -0.45f, 0.0f, //13 left
         //head
        0.0f, -0.35f, 0.0f, // basically the neck 14 
        0.05f, -0.32f, 0.0f, // right ear 15
		-0.05f, -0.32f, 0.0f, //left ear 16
        

        // the prison guard
        0.85f,  -0.35f, 0.0f,  // top right
        0.85f, -0.5f, 0.0f,  // bottom right
        0.75f, -0.5f, 0.0f,  // bottom left
        0.75f,  -0.35f, 0.0f   // top left

    };

    GLuint indices[] = {
        0, 3, 1,   // first square
        1, 3, 2,
        //arms
        0, 4, 5,
        3, 6, 7,
        //leg indices
        1,11, 10,
        10, 12, 1,
        2, 8, 9,
		9, 13, 2,
        //head
        14, 15, 16,

         
        17, 20, 18,
        18, 20, 19,    // second square
    };

    GLfloat ground[] = {
		-1.0f, -0.5f, 0.0f,
		 1.0f, -0.5f, 0.0f,
		 1.0f, -1.0f, 0.0f,
		-1.0f, -1.0f, 0.0f
	};
    GLuint groundindices[] = {
        0, 1, 2,
        2, 3, 0,
    };

    GLfloat health[] = {
        -0.01, -0.01, 0.0,
        -0.01, 0.01, 0.0,
        0.01, 0.01, 0.0,
        0.01, -0.01, 0.0,
    };

    GLuint indiceshealth[] = {
        0,1,2,
        2,3,0,
    };

    GLfloat cross[] = {
        -0.7f, -0.5f, 0.0f,
        -0.7f, -0.25f, 0.0f,
        -0.6f, -0.25f, 0.0f,
        -0.6f, -0.5f, 0.0f,

		-0.8f, -0.41f, 0.0f,
		-0.8f , -0.33f, 0.0f,
		-0.5f, -0.33f, 0.0f,
		-0.5f, -0.41f, 0.0f,
    };

    GLuint crossindices[] = {
        0,1,2,
        2,3,0,

		4,5,6,
		6,7,4,


    };
    GLuint crossvbo, crossvao, crossvio;
    glGenVertexArrays(1, &crossvao);
    glGenBuffers(1, &crossvbo);
    glGenBuffers(1, &crossvio);

    glBindVertexArray(crossvao);
    glBindBuffer(GL_ARRAY_BUFFER, crossvbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(cross), cross, GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, crossvio);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(crossindices), crossindices, GL_STATIC_DRAW);
    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        3 * sizeof(float),
        (void*)0
    );
    glEnableVertexAttribArray(0);

    GLuint hVBO, hVAO, hIBO;
	glGenVertexArrays(1, &hVAO);
    glGenBuffers(1, &hVBO);
	glGenBuffers(1, &hIBO);
	glBindVertexArray(hVAO);
	glBindBuffer(GL_ARRAY_BUFFER, hVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(health), health, GL_STATIC_DRAW);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, hIBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indiceshealth), indiceshealth, GL_STATIC_DRAW);
	glVertexAttribPointer(
		0,
		3,
		GL_FLOAT,
		GL_FALSE,
		3 * sizeof(float),
		(void*)0
	);
	glEnableVertexAttribArray(0);

    float centerX = 0.80f + squarePositions2.x;
    float centerY = 0.00f + squarePositions2.y;

    float centercrossx = -0.65f; //+ crossposition.x;
    float centercrossy = -0.375f; // +crossposition.y;
    std::cout << "Square center: " << centerX << ", " << centerY << std::endl;

    // Vao, VBO, VIO for the ground
	GLuint groundVBO, groundVAO, groundIBO;
	glGenVertexArrays(1, &groundVAO);
	glGenBuffers(1, &groundVBO);
    glGenBuffers(1, &groundIBO);

	glBindVertexArray(groundVAO);

	glBindBuffer(GL_ARRAY_BUFFER, groundVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(ground), ground, GL_STATIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, groundIBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

	glVertexAttribPointer(
		0,
		3,
		GL_FLOAT,
		GL_FALSE,
		3 * sizeof(float),
		(void*)0
	);

	glEnableVertexAttribArray(0);

    // Create VAO, VBO, and IBO
    GLuint vbo, vao, ibo;
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glGenBuffers(1, &ibo);

    // Bind VAO
    glBindVertexArray(vao);

    // Bind VBO
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // Bind IBO
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // Describe the data in the buffer
    glVertexAttribPointer(
        0,                // attribute 0, must match layout in shader
        3,                // size of each attribute (3 floats)
        GL_FLOAT,         // type
        GL_FALSE,         // normalize?
        3 * sizeof(float),// stride
        (void*)0          // offset
    );
    glEnableVertexAttribArray(0);




    glm::mat4 trans1 = glm::mat4(1.0f);
    glm::mat4 trans2 = glm::mat4(1.0f);

    // Set callbacks
    glfwSetFramebufferSizeCallback(window, window_callback);
    glfwSetScrollCallback(window, scroll_callback);
    static double lastTime = glfwGetTime();
    // Main render loop
    while (!glfwWindowShouldClose(window)) {
        // Swap buffers
        glfwSwapBuffers(window);
        // Check for events
        glfwPollEvents();

        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, true);
        if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
            if (!spacePressed) {
               
                bulletVisible = true;
                bulletPosition = squarePositions; 
            }
            spacePressed = true;
        }
        else {
            spacePressed = false;
        }
        // Clear the screen
        glClear(GL_COLOR_BUFFER_BIT);

        // Use shader
        glUseProgram(programID);

        float angle = (float)glfwGetTime() * 180;

        // Apply transformations
        trans1 = glm::mat4(1.0f);
        trans1 = glm::translate(trans1, squarePositions);

        trans2 = glm::mat4(1.0f);
        trans2 = glm::translate(trans2, squarePositions2);

        
        double currentTime = glfwGetTime();
        float deltaTime = (float)(currentTime - lastTime);
        lastTime = currentTime;
        double timeinair = 0.0;
		static float currentposition = squarePositions.y;   
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS && !isJumping) {
            isJumping = true;
            jumpstart = glfwGetTime();
            velocity = 0.01f;
            initialheight = squarePositions.y;

            // std::cout << squarePositions.y << std::endl;
        }


        if (isJumping) {
            velocity += gravity * (deltaTime * 60.0f);
            squarePositions.y += velocity * (deltaTime * 60.0f);

            // stay to ground level
            if (squarePositions.y <= -0.0019f) {
                squarePositions.y = 0.0f; // stop at ground
                isJumping = false;
                velocity = 0.0f;
            }
        }

        float bulletpos = 0.0f;
		float moveSpeed = 0.7f;
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {

            squarePositions.x -= moveSpeed * deltaTime *0.7;
			//std::cout << squarePositions.x << std::endl;
			bulletpos = squarePositions.x;
            if (squarePositions.x < -0.95f) {
                squarePositions.x = -0.95f;
            }
        }
		//std::cout << "Bullet pos: " << bulletpos << std::endl;
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
            squarePositions.x += moveSpeed * deltaTime *0.7;
            bulletpos = squarePositions.x;
            std::cout << squarePositions.x << std::endl;
            if (squarePositions.x > 0.95f) {
                squarePositions.x = 0.95f;
            }
        }

        // Bind VAO
        glBindVertexArray(vao);
        
        // Send variables to shaders via uniforms
        unsigned int transformLoc = glGetUniformLocation(programID, "transform");
       // glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(trans1));

        unsigned int transformLoc2 = glGetUniformLocation(programID, "color");
        glm::vec4 color = glm::vec4(0.5f, 1.0f, 0.5f, 0.0f);

        glUniform4fv(transformLoc2, 1, glm::value_ptr(color));

        
        if (bulletVisible) {
			bulletPosition.x += 0.00095f * deltaTime*1000;
			bulletpos = bulletPosition.x;
            // Draw the bullet at a fixed or dynamic position
            glm::mat4 bulletTrans = glm::mat4(1.0f);
			float bulletangle = glfwGetTime() * 360.0f;
            bulletTrans = glm::translate(bulletTrans, bulletPosition);
            // Send bullet transform to shader
            glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(bulletTrans));

            // Use a different color for the bullet
            glm::vec4 bulletColor = glm::vec4(1.0f, 1.0f, 0.0f, 1.0); // yellow
            glUniform4fv(transformLoc2, 1, glm::value_ptr(bulletColor));

            // Draw the bullet
            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
            //std::cout << "Bullet Position: " << bulletPosition.x << ", " << bulletPosition.y << ", " << bulletPosition.z << std::endl;
			//std::cout << "Square positions: " << squarePositions2.x << ", " << squarePositions2.y << ", " << squarePositions2.z << std::endl;
       
        }

        if (square2Visible) {
            glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(trans2));
            glUniform4fv(transformLoc2, 1, glm::value_ptr(color)); 
            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, (void*)(27 * sizeof(GLuint)));
            if (fabs(squarePositions.x - centerX) < 0.01f &&
				squarePositions.y - centerY < 0.01f)
            {
                playerhitcount++;
				if (playerhitcount > 2) {
					playerhitcount = 2;
				}
                squarePositions.x = squarePositions.x - 0.3f;
                if (playerhitcount == 2){
                    squareVisible = false;
                    bulletVisible = false;
                    squarePositions.x = 999.0f;
                    squarePositions.y = -999.0f;
					//std::cout << "Player hit count: " << playerhitcount << std::endl;
                }
                
            }
            if (fabs(squarePositions.x - centercrossx) < 0.01f) {
                playerhitcount--;
				if (playerhitcount < 0) {
					playerhitcount = 0;
				}
              //  std::cout << "Player revived!" << std::endl;

            }
           // std::cout << "Player hit count: " << playerhitcount << std::endl;

            
            
        }
        if (squareVisible&&playerhitcount==0) {
			glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(trans1));
			glUniform4fv(transformLoc2, 1, glm::value_ptr(color)); 
			glDrawElements(GL_TRIANGLES, 27, GL_UNSIGNED_INT, 0);

        }
        else if (squareVisible && playerhitcount == 1) {
            glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(trans1));
            glUniform4fv(transformLoc2, 1, glm::value_ptr(glm::vec3(1.0f,0.0f,0.0f)));
            glDrawElements(GL_TRIANGLES, 27, GL_UNSIGNED_INT, 0);
        }

        //std::cout << "value is" << bulletPosition.x - centerX << std::endl;
        if (bulletVisible && fabs(bulletPosition.x - centerX) < 0.01f 
            && fabs(bulletPosition.y - centerY) < 0.01f) {
            hitcount--;
			bulletVisible = false;
            if (hitcount == 0) {
                square2Visible = false;
            }
			
            //std::cout << "Hit count: " << hitcount << std::endl;
             
        }
        
        for (int i = hitcount-1; i >= 0 ; i--) {
            glm::mat4 healthTrans = glm::mat4(1.0f);
            healthTrans = glm::translate(healthTrans, positions[i]);
            healthTrans = glm::rotate(healthTrans, (float)glfwGetTime() * 100, glm::vec3(0.0f, 0.0f, 1.0f));
            unsigned int transformLoc = glGetUniformLocation(programID, "transform");
            glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(healthTrans));
            glm::vec4 healthColor = glm::vec4(0.8f, 0.0f, 0.0f, 1.0); // red
            unsigned int colorLoc = glGetUniformLocation(programID, "color");
            glUniform4fv(colorLoc, 1, glm::value_ptr(healthColor));
            glBindVertexArray(hVAO);
            glDrawElements(GL_TRIANGLES, 18, GL_UNSIGNED_INT, 0);
        }
		
		glm::vec4 groundColor = glm::vec4(0.5f, 0.5f, 0.5f, 1.0);
		glm::mat4 groundTrans = glm::mat4(1.0f);
		glUniform4fv(transformLoc2, 1, glm::value_ptr(groundColor));
        glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(groundTrans));
		glBindVertexArray(groundVAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        glm::vec4 crosscolor = glm::vec4(0.0f, 1.0f, 0.0f, 0.0f);
		glm::mat4 crosstrans = glm::mat4(1.0f);
		crosstrans = glm::translate(crosstrans, glm::vec3(-0.65f,-0.375f,0.0f));
		crosstrans = glm::rotate(crosstrans, (float)glfwGetTime() * 100, glm::vec3(0.0f, 1.0f, 0.0f));
		crosstrans = glm::translate(crosstrans, glm::vec3(0.65f, 0.375f, 0.0f));
        glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(crosstrans));
		glUniform4fv(transformLoc2, 1, glm::value_ptr(crosscolor));
		glBindVertexArray(crossvao);
		glDrawElements(GL_TRIANGLES,12, GL_UNSIGNED_INT, 0);
        
    }

    // Cleanup
    glDeleteBuffers(1, &vbo);
    glDeleteBuffers(1, &ibo);
    glDeleteVertexArrays(1, &vao);
    glDeleteProgram(programID);



    // Terminate GLFW
    glfwTerminate();
    return 0;
}
