/* File: LinearInterpolater2D.i */
%module "LinearInterpolater2D"
%include "typemaps.i"

/* Map output parameters passed by reference to return values of the function (the python
   interface class won't have these as function arguments, and
   will return a tuple containing the original return value and the remapped output values. */
%apply float& OUTPUT { float& valueY, float& valueX };

/* Typemap magic to convert the Init method which takes an array of Point2D and an integer (npoints) to
   a method which just takes a python list of SWIGged Point2D objects.
   See http://www.swig.org/Doc3.0/Python.html#Python_nn58 */
%typemap(typecheck, precedence=SWIG_TYPECHECK_POINTER) (HamJet::RTE::Utilities::Point2D const points[], uint8_t npoints)
{
    $1 = PyList_Check($input) ? 1 : 0;
}
%typemap(in) (HamJet::RTE::Utilities::Point2D const points[], uint8_t npoints)
{
    int i;
    if (!PyList_Check($input))
    {
        PyErr_SetString(PyExc_ValueError, "Expecting a list");
        SWIG_fail;
    }
    $2 = PyList_Size($input);
    $1 = (HamJet::RTE::Utilities::Point2D *) malloc(($2)*sizeof(HamJet::RTE::Utilities::Point2D));
    for (i = 0; i < $2; i++)
    {
        PyObject *o = PyList_GetItem($input,i);
        HamJet::RTE::Utilities::Point2D *ppoint;
        if (!SWIG_IsOK(SWIG_ConvertPtr(o, (void **) &ppoint, SWIGTYPE_p_HamJet__RTE__Utilities__Point2D, 0)))
        {
            free($1);
            SWIG_exception_fail(SWIG_TypeError, "in method '$symname', expecting type Point2D");
        }
        memcpy( &$1[i], ppoint, sizeof(HamJet::RTE::Utilities::Point2D));
    }
}
%typemap(freearg) (HamJet::RTE::Utilities::Point2D const points[], uint8_t npoints)
{
    if ($1) free($1);
}


%{
#include "HamRTime/Utilities/LinearInterpolater2D.h"
%}

/* Note - this interface file ONLY generates a wrapper for the Point2D class.
   The LinearInterpolator class is templated, and SWIG can only generate interfaces for
   specific template instances. Since the template argument is actually a parameter,
   interfaces for the LinearInterpolater2D are only generated where they are needed
   (e.g. in JetModel.i) */

%rename("RTE_Utilities_Point2D") HamJet::RTE::Utilities::Point2D;

%include "HamRTime/Utilities/LinearInterpolater2D.h"
