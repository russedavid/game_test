#pragma once
#include "story.h"

namespace story {
// An addressable, present-tense snapshot. The desk may load a copy on
// request. It has no access to game input, an event stream or past states.
struct Bookmark {
    Run run;
    bool inside=false;
    float x=0,z=0,facing=0;
    bool reading=false,waking=false;
    int room=0;
    static string defaultPath();
    static Bookmark load(const Book &book,const string &path="");
    void save(const Book &book,const string &path="") const;
};
bool compatible(const Book &b,const Run &r);
} // namespace story
