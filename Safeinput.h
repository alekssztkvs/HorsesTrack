#ifndef SAFEINPUT_H
#define SAFEINPUT_H

#include <ios>

    class SafeInput
    {
        public:
            static const std::streamsize max;
            static float safeFloatInput();
            static int safeIntInput();
    };
#endif