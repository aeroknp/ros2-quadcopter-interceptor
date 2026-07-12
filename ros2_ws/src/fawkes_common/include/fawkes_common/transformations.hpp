// This file contains the transformation matrices used accros the simulation
#pragma once
#include "fawkes_common/vector3.hpp"
#include "fawkes_common/matrix.hpp"

Matrix bodyToGlobal(double phi,double theta,double psi);
Matrix globalToBody(double phi,double theta,double psi);
Matrix rollRateBodyToEuler(double phi,double theta,double psi);
Vector3 quaternionToEuler(double qw,double qx,double qy,double qz);
Vector3 LLAtoENU(double latitude,double longitude, double altitude,double latitude0,double longitude0, double altitude0);
Vector3 LLAtoECEF(double latitude,double longitude, double altitude);
Matrix ECEFtoENU(double latitude,double longitude);