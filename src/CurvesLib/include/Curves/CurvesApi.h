#ifndef CURVES_API_H
#define CURVES_API_H


#if defined(_WIN32) && defined(CURVES_SHARED)
#   if defined(CURVES_BUILDING_LIBRARY)
#       define CURVES_API __declspec(dllexport)
#   else
#       define CURVES_API __declspec(dllimport)
#   endif
#else
#   define CURVES_API
#endif

#endif 
