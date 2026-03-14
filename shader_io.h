#ifndef SHADER_IO_H
#define SHADER_IO_H
const char *fetch_shader(const char *path, i8 *error);
i8 compile_shaders(GLuint *id, GLenum type, const char *path);
i8 link_shaders(GLuint *vertexID, GLuint *fragmentID, GLuint *programID);
i8 load_shaders(GLuint *program,
        const char *vertex_path, const char *fragment_path);
i8 reload_shaders(GLuint *program,
        const char *vertex_path, const char *fragment_path);

    #ifdef SHADER_IO_IMPLEMENTATION
const char *fetch_shader(const char *path, i8 *error){
    FILE *file_pointer;
    long size = 0;
    char* content;
    
    /* Read File to get size */
    file_pointer = fopen(path, "rb");
    if(file_pointer == NULL) {
        //fclose(file_pointer);
		printf("cannot open file, perhaps buy more RAM? \\sarcasm\n");
		*error = -1;
        return NULL;
    }
    fseek(file_pointer, 0L, SEEK_END);
    size = ftell(file_pointer)+1;
    fclose(file_pointer);

    /* Read File for Content */
    file_pointer = fopen(path, "r");
    content = memset(malloc(size), '\0', size);
    fread(content, 1, size-1, file_pointer);
    fclose(file_pointer);

    if(content != NULL){
        return content;
    }
    else {
		printf("Cannot load %s!\n", path);
        *error = 0;
        return NULL;
    }
}

i8 compile_shader(GLuint *id, GLenum type, const char *path){
    GLint isCompiled = 0;
    i8 error = 0;
    /* Calls the Function that loads the Shader source code from a file */
    const char* source = fetch_shader(path, &error);
    if(error == -1){
        printf("Failed to fetch %s!\n", path);
        return -1;
    }

    *id = glCreateShader(type);
    if(*id == 0) {
        printf("COULD NOT LOAD SHADER: %s!\n", path);
        return -1;
    }

    glShaderSource(*id, 1, (const char**)&source, NULL);
    glCompileShader(*id);
    glGetShaderiv(*id, GL_COMPILE_STATUS, &isCompiled);

    if(isCompiled == GL_FALSE) { /* Here You should provide more error details to the User*/
        printf("Shader Compiler Error: %s\n", path);
        glDeleteShader(*id);
        return -1;
    }
    return 0;
}	

i8 link_shader(GLuint *vertexID, GLuint *fragmentID, GLuint *programID){
    GLint isLinked = 0;
    GLint maxLength = 0;
    char* infoLog = malloc(1024);

    glAttachShader(*programID, *vertexID);
    glAttachShader(*programID, *fragmentID);

    glLinkProgram(*programID);

    glGetProgramiv(*programID, GL_LINK_STATUS, &isLinked);
    if(isLinked == GL_FALSE) {
        printf("Shader Program Linker Error\n");
        
	    glGetProgramiv(*programID, GL_INFO_LOG_LENGTH, &maxLength);
        glGetProgramInfoLog(*programID, maxLength, &maxLength, &infoLog[0]);

        printf("%s\n", infoLog);

        glDeleteProgram(*programID);

        glDeleteShader(*vertexID);
        glDeleteShader(*fragmentID);
        free(infoLog);

        return -1;
    }

    glDetachShader(*programID, *vertexID);
    glDetachShader(*programID, *fragmentID);

    glDeleteShader(*vertexID);
    glDeleteShader(*fragmentID);
    free(infoLog);
    return 0;
}

i8 load_shaders(GLuint *program, const char *vertex_path, const char *fragment_path){
	assert(program && vertex_path && fragment_path);
	GLuint vertex, fragment;
	GLuint loaded_program = glCreateProgram();
	if(compile_shader(&vertex, GL_VERTEX_SHADER, vertex_path) == -1){
        printf("Cannot compile vertex shader: %s\n", vertex_path);
        return -1;
    }
	if(compile_shader(&fragment, GL_FRAGMENT_SHADER, fragment_path) == -1){
        printf("Cannot compile fragment shader: %s\n", fragment_path);
        return -1;
    }
	printf("vertex: %d\tfragment: %d\tprogram: %d\n", vertex, fragment, *program);
	if(link_shader(&vertex, &fragment, &loaded_program) == -1) return -1;
    *program = loaded_program;
	printf("vertex: %d\tfragment: %d\tprogram: %d\tloaded program: %d\n", vertex, fragment, *program, loaded_program);
    return 0;
}

i8 reload_shaders(GLuint *program, const char *vertex_path, const char *fragment_path){
	assert(program && vertex_path && fragment_path);
	GLuint vertex, fragment;
	GLuint reloaded_program = glCreateProgram();
	if(compile_shader(&vertex, GL_VERTEX_SHADER, vertex_path) == -1){
        printf("Cannot compile vertex shader: %s\n", vertex_path);
        return -1;
    }
	if(compile_shader(&fragment, GL_FRAGMENT_SHADER, fragment_path) == -1){
        printf("Cannot compile fragment shader: %s\n", fragment_path);
        return -1;
    }
	//printf("vertex: %d\tfragment: %d\tprogram: %d\n", vertex, fragment, *program);
	if(link_shader(&vertex, &fragment, &reloaded_program) == -1) return -1;
	//printf("vertex: %d\tfragment: %d\tprogram: %d\treloaded program: %d\n", vertex, fragment, *program, reloaded_program);
	if(reloaded_program){
		glDeleteProgram( *program );
		*program = reloaded_program;
	}
    return 0;
}
    #endif
#endif
