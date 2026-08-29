#include <cstdint>
#include <LedState.h>

class Led {
public:
    explicit Led(uint8_t pin, long interval)
        : _pin(pin)
        , _interval(interval)
        , _state(LedState::OFF)
        , _lastChangeTime(0)
    {}
    
    void init();
    void set(LedState state);
    void update();
    
    private:
    uint8_t _pin;
    long _interval;
    LedState _state;
    unsigned long _lastChangeTime; 

    LedState getState() const { return _state; }
    uint8_t getPin() const { return _pin; }
};