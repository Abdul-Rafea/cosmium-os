class Timer {
private:
    float timer;
    float interval;

public:
    Timer(float interval) {
        this->timer = interval;
        this->interval = interval;
    }

    bool update(float deltaTime) {
        timer += deltaTime;
        
        if(timer >= interval) {
            timer = 0.0f;
            return true;
        }
        else {
            return false;
        }
    }
};