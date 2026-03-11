template <typename T>
class Warrior {
    private:
        T name;
        int height;
        int width;
        bool check(int a);
    public:
        Warrior(T name,int height,int width);
        Warrior();
        T getName() const;
        int getHeight() const;
        int getWidth() const;
        void setName(T name);
};

#include "class.cpp"

