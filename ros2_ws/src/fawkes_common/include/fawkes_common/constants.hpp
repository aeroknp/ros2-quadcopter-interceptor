// This file contains all the constants required across the simulation
#pragma once
#include <cmath>

constexpr double gSurface=9.7803;
constexpr double rhoSurface=1.225;

constexpr double DEG2RAD = M_PI/180.0;
constexpr double RAD2DEG = 180.0/M_PI;

constexpr double CdLower=0.56;
constexpr double CdUpper=1.04;
constexpr double AreaLower=0.035;
constexpr double AreaUpper=0.065;

constexpr double CdTrue=0.8;
constexpr double AreaTrue=0.05;

constexpr double mass=2.0;
constexpr double Ixx=0.044;
constexpr double Iyy=0.044;
constexpr double Izz=0.022;

constexpr double denMin=1e-6;

constexpr double WGS84_A = 6378137.0;
constexpr double WGS84_B = 6356752.314245;
constexpr double WSG84_E2 = 1.0 - (WGS84_B*WGS84_B)/(WGS84_A*WGS84_A);

