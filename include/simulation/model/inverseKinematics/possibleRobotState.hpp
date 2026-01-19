#pragma once


enum class PossibleRobotStateTypes {
    NoPossibleState,
    OnePossibleState,
    TwoPossibleStates,
    AnyStatePossible
};

class PossibleRobotState {
public:
    PossibleRobotState(PossibleRobotStateTypes type, float value1=0.f, float value2=0.f)
        : type(type),
          value1(value1),
          value2(value2) {
    }

    PossibleRobotStateTypes type;
    float value1;
    float value2;
};
