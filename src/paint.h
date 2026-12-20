#pragma once
#include "geo.h"
#include <unordered_set>
#include <unordered_map>

// All inputs are RGBA8. The mask's spare alpha receives the support radius
// for the original paint. Only the in-memory copy of the mask is modified.
Image extendWash(Image base,Image wash,Image mask,const std::unordered_set<unsigned> &ground);

struct RoofSample {V ratio; float fraction;};
using RoofGains=std::unordered_map<unsigned,RoofSample>;
RoofGains measureSnow(Image base,Image wash,Image mask,const std::unordered_set<unsigned> &roofIDs);
