

template <typename T>
Warrior<T>::Warrior(T name,int height,int width){
    this->name=name;
    if(check(height)){
        this->height=height;
    }
    if(check(width)){
        this->width=width;
    }
    
}
template <typename T>
Warrior<T>::Warrior(){
    this->name=1;
    this->height=666;
    this->width=6;
}
template <typename T>
T Warrior<T>::getName()const {
    return this->name;
}
template <typename T>
int Warrior<T>::getHeight()const {
    return this->height;
}
template <typename T>
int Warrior<T>::getWidth()const{
    return this->width;
}
template <typename T>
void Warrior<T>::setName(T name){
    this->name=name;
}
template <typename T>
bool Warrior<T>::check(int a){
    if(a>0){
        return true;
    }
    return false;
}