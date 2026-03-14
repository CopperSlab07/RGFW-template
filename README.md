# RGFW template (CopperSlab07) v0.1

## Features (for now):
    * Uses GLAD (link with the source file in ext/, or compile it to a shared object with the .mk included)
        * still have to change the main Makefile if you want to statically link with GLAD.
    * Uses RGFW (I still do not know how to use Github hyperlinks thingy, don't mind now though)
    * R to reload shaders
    * Esc (or close event, depending on your Desktop Environment) to close/exit
    * Preset: triangle, with 3 primary colors at 3 vertices
    * Has depth buffer flag enabled, in case you want to rotate a cube or something...

## TODOs:
    * Proper error handling & printing
    * Organize the code (!)
    * License (I'll probably go with GNU or sth, idk)
