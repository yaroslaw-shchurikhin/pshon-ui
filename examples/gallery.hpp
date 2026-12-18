#pragma once

struct gallery_state_t {
    char name[80]{};
    bool enabled = true;
    bool saved = false;
};

void gallery(gallery_state_t& state);
