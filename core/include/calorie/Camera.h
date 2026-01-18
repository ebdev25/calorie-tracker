// Camera.h
#pragma once
#include "Image.h"
#include <optional>

// what does a camera need? a way to open and close, a way to get frames, a way to know its usable
// no interface feature in C++ like in Java, must use an abstract class with pure virtual functions
// someone in a stack overflow also mentioned templates: "Do you really need interfaces? C++ has a vast support for templates. 
// Just write your functions receiving templates, and ensure the passed types have the require methods to don't cause compile errors, 
// so you don't impose your users to inherit from anything to use your methods." Not sure if this is valid or not though. Going with C++ abstract class.

// Also: difference between having class in header vs having class in a cpp file? Not sure. This is a header though and supposed to be an abstract class
// thus there shouldn't actually be any concrete implementation of the methods since that'll all be dependent on platform
class Camera {
    protected:
        Camera() = default; // blank constructor, since its in 'protected', only classes that inherit from this, like the platform specific classes, can call the constructor
    public: // is public right here? The platform headers need to be able to link to this abstract camera class and use it, right? I think that's what public is for.
        virtual ~Camera(){} // blank destructor
        virtual void open() = 0; // pure virtual open camera method ---> unsure if the open and close virtual methods should have int return types,
        virtual void close() = 0; // pure virtual close camera method ---> or just keep return type as void since might not matter at pure virtual level?
        virtual std::optional<Image> capture() = 0; // pure virtual get frame method, optional wrap here communicates that there may or may NOT be a valid Image returned
        virtual bool is_open() const = 0; // pure virtual if camera open check, const at end here means the function doesn't modify the state of the object
        virtual bool is_available() const = 0; // pure virtual if camera exists check, same const reason as above
};
// Extra things I'm not sure I should add in a pure virtual/abstract Camera interface/class -
// fields for the camera itself, like, FOV, x and y position of camera, frame rate, focus, etc
// or if those fields should be left up to the platform specific implementation and if we only need these methods
// Missing any other useful methods? I don't know. - No, I shouldn't define camera variables/fields here, should all be
// left to the implementation. 