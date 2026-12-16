
#pragma once
#include <math.h>
#include <stddef.h>
#include "../utils.h"
#include <stdio.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

typedef enum {
    CONST_M2 = 0,
    CONST_S2,
    CONST_N2,
    CONST_K1,
    CONST_O1
} ConstituentId;

typedef struct {
    ConstituentId id;
    const char *name;
    double H;     /* Station amplitude (ft) */
    double a;     /* Angular speed (deg/hr) */
    double K;     /* Station phase lag / epoch (deg) */
} StationHarmonic;

typedef struct {
    double f;     /* Computed node factor */
    double H;     /* Station amplitude (ft) */
    double a;     /* Angular speed (deg/hr) */
    double V0;    /* Computed equilibrium argument at t = 0 (deg) */
    double u;     /* Computed nodal phase correction (deg) */
    double K;     /* Station phase lag / epoch (deg) */
} TidalConstituent;

typedef struct {
    double s;     /* Moon mean longitude (deg) */
    double h;     /* Sun mean longitude (deg) */
    double p;     /* Lunar perigee mean longitude (deg) */
    double N;     /* Moon ascending node longitude (deg) */
} AstroAngles;

Internal double wrap_deg(double deg) {
    double r = fmod(deg, 360.0);
    return (r < 0.0) ? (r + 360.0) : r;
}

Internal double deg_to_rad(double deg) {
    return deg * (M_PI / 180.0);
}

Internal double rad_to_deg(double rad) {
    return rad * (180.0 / M_PI);
}

/* Julian Day from UTC calendar date and hour */
Internal double julian_day_utc(int year, int month, int day, double hour_utc) {
    if (month <= 2) {
        year -= 1;
        month += 12;
    }
    int A = year / 100;
    int B = 2 - A + (A / 4);
    double jd_day = floor(365.25 * (year + 4716)) +
                    floor(30.6001 * (month + 1)) +
                    day + B - 1524.5;
    return jd_day + (hour_utc / 24.0);
}

/* Fundamental lunar/solar mean longitudes (degrees) for Julian centuries from J2000.0 */
Internal AstroAngles compute_astro_angles(double jd) {
    double T = (jd - 2451545.0) / 36525.0;
    AstroAngles ang;
    ang.s = wrap_deg(218.3164477 + 481267.88123421 * T);
    ang.h = wrap_deg(280.4664567 + 36000.76982779 * T);
    ang.p = wrap_deg(83.3532465  + 4069.01372875  * T);
    ang.N = wrap_deg(125.0445479 - 1934.13628910  * T);
    return ang;
}

/* Build active TidalConstituent array with offline f, u, and V0 at t = 0 */
Internal void build_constituents(const StationHarmonic *station,size_t count,const AstroAngles *ang,TidalConstituent *out) {
    double Nr = deg_to_rad(ang->N);
    double two_Nr = deg_to_rad(2.0 * ang->N);

    /* Standard semidiurnal nodal factor & phase approximations */
    double f_sd = 1.0 - 0.0373 * cos(Nr);
    double u_sd_deg = rad_to_deg(atan2(-2.14 * sin(Nr), 1.0 - 0.17 * cos(Nr)));

    /* Standard K1 and O1 nodal factor & phase approximations */
    double f_k1 = sqrt(pow(1.0 + 0.189 * cos(Nr), 2.0) + pow(0.189 * sin(Nr), 2.0));
    double u_k1_deg = rad_to_deg(atan2(-0.189 * sin(Nr), 1.0 + 0.189 * cos(Nr)));

    double f_o1 = 1.0 + 0.189 * cos(Nr) + 0.006 * cos(two_Nr);
    double u_o1_deg = 10.8 * sin(Nr) - 1.3 * sin(2.0 * Nr);

    for (size_t i = 0; i < count; ++i) {
        const StationHarmonic *sh = &station[i];
        out[i].H = sh->H;
        out[i].a = sh->a;
        out[i].K = sh->K;
        out[i].f = 1.0;
        out[i].u = 0.0;
        out[i].V0 = 0.0;

        switch (sh->id) {
            case CONST_M2:
                out[i].f = f_sd;
                out[i].u = u_sd_deg;
                out[i].V0 = wrap_deg(2.0 * (ang->h - ang->s));
                break;
            case CONST_S2:
                out[i].f = 1.0;
                out[i].u = 0.0;
                out[i].V0 = 0.0;
                break;
            case CONST_N2:
                out[i].f = f_sd;
                out[i].u = u_sd_deg;
                out[i].V0 = wrap_deg(2.0 * ang->h - 3.0 * ang->s + ang->p);
                break;
            case CONST_K1:
                out[i].f = f_k1;
                out[i].u = u_k1_deg;
                out[i].V0 = wrap_deg(ang->h + 90.0);
                break;
            case CONST_O1:
                out[i].f = f_o1;
                out[i].u = u_o1_deg;
                out[i].V0 = wrap_deg(ang->h - 2.0 * ang->s - 90.0);
                break;
        }
    }
}

Internal double predict_tide(double t,double h0,const TidalConstituent *constituents,size_t count,int angles_in_degrees) {
    double total = h0;

    for (size_t i = 0; i < count; ++i) {
        const TidalConstituent *c = &constituents[i];
        double phase = c->a * t + (c->V0 + c->u) - c->K;

        if (angles_in_degrees) {
            phase = deg_to_rad(phase);
        }

        total += c->f * c->H * cos(phase);
    }

    return total;
}




