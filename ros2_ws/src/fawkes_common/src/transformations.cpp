#include <cmath>
#include <algorithm>
#include "fawkes_common/transformations.hpp"
#include "fawkes_common/constants.hpp"
using namespace std;

// Converts vector from body to global state
Matrix bodyToGlobal(double phi,double theta, double psi){

    double sphi=sin(phi);
    double cphi=cos(phi);

    double stheta=sin(theta);
    double ctheta=cos(theta);
    
    double spsi=sin(psi);
    double cpsi=cos(psi);

    return Matrix(ctheta*cpsi,sphi*stheta*cpsi-cphi*spsi,cphi*stheta*cpsi+sphi*spsi,
                  ctheta*spsi,sphi*stheta*spsi+cphi*cpsi,cphi*stheta*spsi-sphi*cpsi,
                  -stheta,sphi*ctheta,cphi*ctheta);
}

// Converts vector from global to body state
Matrix globalToBody(double phi, double theta, double psi){
    return bodyToGlobal(phi,theta,psi).transpose();
}

// Converts the roll rates from body state to euler state
Matrix rollRateBodyToEuler(double phi,double theta, double psi){

    double sphi=sin(phi);
    double cphi=cos(phi);

    double ctheta=cos(theta);
    double ttheta=tan(theta);

    return Matrix(1.0,sphi*ttheta,cphi*ttheta,
                  0.0,cphi,-sphi,
                  0.0,sphi/ctheta,cphi/ctheta);
}

Vector3 quaternionToEuler(double qw,double qx,double qy,double qz){

    double phi = atan2(2*(qw*qx+qy*qz),1-2*(qx*qx+qy*qy));

    double value = 2*(qw*qy-qz*qx);
    value = std::clamp(value,-1.0,1.0);
    double theta = asin(value);

    double psi = atan2(2*(qw*qz+qy*qx),1-2*(qz*qz+qy*qy));

    return Vector3(phi,theta,psi);
}

Vector3 LLAtoECEF(double latitude,double longitude, double altitude){

    latitude *= DEG2RAD;
    longitude *= DEG2RAD;

    double sinLat = sin(latitude);
    double cosLat = cos(latitude);

    double sinLon = sin(longitude);
    double cosLon = cos(longitude);

    double N = WGS84_A/sqrt(1.0 - WSG84_E2*sinLat*sinLat);

    double x = (N + altitude)*cosLat*cosLon;
    double y = (N + altitude)*cosLat*sinLon;
    double z = (N*(1.0-WSG84_E2) + altitude)*sinLat;

    return Vector3(x,y,z);
}

Matrix ECEFtoENU(double latitude,
                 double longitude){

    latitude *= DEG2RAD;
    longitude *= DEG2RAD;

    double sinLat = std::sin(latitude);
    double cosLat = std::cos(latitude);

    double sinLon = std::sin(longitude);
    double cosLon = std::cos(longitude);

    return Matrix(-sinLon,cosLon,0,
                  -sinLat*cosLon,-sinLat*sinLon,cosLat,
                   cosLat*cosLon,cosLat*sinLon,sinLat
    );
}

Vector3 LLAtoENU(double latitude,double longitude, double altitude,double latitude0,double longitude0, double altitude0){

    Vector3 current = LLAtoECEF(latitude,longitude,altitude);
    Vector3 origin = LLAtoECEF(latitude0,longitude0,altitude0);

    Vector3 delta = current - origin;
    Matrix rotation = ECEFtoENU(latitude0,longitude0);

    return rotation*delta;
}

