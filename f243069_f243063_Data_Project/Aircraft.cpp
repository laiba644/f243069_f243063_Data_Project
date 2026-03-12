#include "Aircraft.h"

Aircraft::Aircraft() : flightID(""), model(""), fuelLevel(0), origin(""),
destination(""), status(""), priority(4), x(0), y(0), timestamp(0) {
}

Aircraft::Aircraft(string id, string m, int fuel, string orig, string dest,
    string stat, int prior, int px, int py)
    : flightID(id), model(m), fuelLevel(fuel), origin(orig),
    destination(dest), status(stat), priority(prior), x(px), y(py), timestamp(0) {
}