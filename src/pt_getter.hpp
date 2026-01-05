struct pt_getter {
    long x;
    long y;
    void * ptr;
    int red;
    int green;
    int blue;
    bool mouse_pressed;
    bool shift_pressed;
    pt_getter();
    ~pt_getter();
    void get();
};