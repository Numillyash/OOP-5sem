#ifndef _CURSOR_
#define _CURSOR_
#define _SILENCE_EXPERIMENTAL_FILESYSTEM_DEPRECATION_WARNING 


class Cursor {
private:
    int x_{0}, y_{0};
public:
    int get_x() const
    {
        return x_;
    }
    int get_y() const
    {
        return y_;
    }

    void set_pos(int new_x, int new_y)
    {
        x_ = new_x;
        y_ = new_y;
    }
    Cursor() = default;
    ~Cursor() = default;
};


#endif