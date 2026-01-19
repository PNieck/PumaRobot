#include <simulation/model/inverseKinematics.hpp>

#include <simulation/model/inverseKinematics/possibleRobotState.hpp>

#include <stdexcept>


float NormalizeAngle(float angle) {
    while (angle < 0.f)
        angle += glm::two_pi<float>();

    while (angle >= glm::two_pi<float>())
        angle -= glm::two_pi<float>();

    return angle;
}


struct Target {
    Target(const Frame& f):
        p(f.position)
    {
        const glm::mat3 rotation(f.orientation);

        x = rotation * glm::vec3(1, 0, 0);
        y = rotation * glm::vec3(0, 1, 0);
        z = rotation * glm::vec3(0, 0, 1);
    }

    glm::vec3 p;
    glm::vec3 x;
    glm::vec3 y;
    glm::vec3 z;
};


struct RobotStateInDevelopment {
    std::optional<float> q2;

    std::optional<float> a1;
    std::optional<float> a2;
    std::optional<float> a3;
    std::optional<float> a4;
    std::optional<float> a5;

    [[nodiscard]]
    RobotState ToRobotState() const {
        return {
            q2.value(),
            a1.value(),
            a2.value(),
            a3.value(),
            a4.value(),
            a5.value()
        };
    }
};


bool CalculateA1(RobotStateInDevelopment& state, const Target& target, const RobotParameters& params)
{
    const float numerator = target.p[0] - params.l4 * target.z[0];
    const float denominator = target.p[2] - params.l4 * target.z[2];

    if (denominator == 0.f && numerator != 0.f)
        return false;

    if (denominator == 0.f && numerator == 0.f) {
        state.a1 = 0.f;
        return true;
    }

    state.a1 = std::atan(numerator / denominator);
    return true;
}


bool CalculateA4(RobotStateInDevelopment& state, const Target& target, const RobotParameters& params)
{
    const float c1 = std::cos(state.a1.value());
    const float s1 = std::sin(state.a1.value());

    const float v = c1 * target.z[0] - s1 * target.z[2];

    if (v < -1.f || v > 1.f)
        return false;

    state.a4 = std::asin(v);
    return true;
}


bool CalculateA5(RobotStateInDevelopment& state, const Target& target, const RobotParameters& params)
{
    const float s1 = std::sin(state.a1.value());
    const float c1 = std::cos(state.a1.value());

    const float c4 = std::cos(state.a4.value());

    const float s5_numerator = s1 * target.y[2] - c1 * target.y[0];
    const float s5_denominator = c4;

    const float c5_numerator = c1 * target.x[0] - s1 * target.x[2];
    const float c5_denominator = c4;

    if (s5_denominator == 0.f && s5_numerator != 0.f)
        return false;

    if (c5_denominator == 0.f && c5_numerator != 0.f)
        return false;

    if (s5_denominator == 0.f && s5_numerator == 0.f && c5_denominator == 0.f && c5_numerator == 0.f) {
        state.a5 = 0.f;
        return true;
    }

    if (s5_denominator == 0.f && s5_numerator == 0.f) {
        state.a5 = std::acos(c5_numerator / c5_denominator);
        return true;
    }

    if (c5_denominator == 0.f && c5_numerator == 0.f) {
        state.a5 = std::asin(s5_numerator / s5_denominator);
        return true;
    }

    const float s5 = s5_numerator / s5_denominator;
    const float c5 = c5_numerator / c5_denominator;

    state.a5 = std::atan2(s5, c5);
    return true;
}


bool CalculateA2(RobotStateInDevelopment& state, const Target& target, const RobotParameters& params)
{
    const float c1 = std::cos(state.a1.value());
    const float s1 = std::sin(state.a1.value());

    const float c4 = std::cos(state.a4.value());
    const float s4 = std::sin(state.a4.value());

    const float numerator = -(c1 * c4 * (target.p[1] - params.l4 * target.z[1] - params.l1) + params.l3*(target.z[2] + s1*s4));
    const float denominator = c4 * (target.p[2] - params.l4 * target.z[2]) - c1*params.l3*target.z[1];

    if (numerator == 0.f && denominator == 0.f) {
        state.a2 = 0.f;
        return true;
    }

    if (numerator != 0.f && denominator == 0.f)
        return false;

    state.a2 = std::atan(numerator / denominator);
    return true;
}


bool CalculateA3(RobotStateInDevelopment& state, const Target& target, const RobotParameters& params)
{
    const float c1 = std::cos(state.a1.value());
    const float s1 = std::sin(state.a1.value());

    const float c4 = std::cos(state.a4.value());
    const float s4 = std::sin(state.a4.value());

    const float s3_numerator = -target.z[1];
    const float s3_denominator = c4;

    const float c3_numerator = target.z[2] + s1 * s4;
    const float c3_denominator = c1*c4;

    if (s3_denominator == 0.f && s3_numerator != 0.f)
        return false;

    if (c3_denominator == 0.f && c3_numerator != 0.f)
        return false;

    if (s3_denominator == 0.f && s3_numerator == 0.f && c3_denominator == 0.f && c3_numerator == 0.f) {
        state.a3 = 0.f;
        return true;
    }

    if (s3_denominator == 0.f && s3_numerator == 0.f) {
        state.a3 = std::acos(c3_numerator / c3_denominator);
        return true;
    }

    if (c3_denominator == 0.f && c3_numerator == 0.f) {
        state.a3 = std::asin(s3_numerator / s3_denominator);
        return true;
    }

    const float s3 = s3_numerator / s3_denominator;
    const float c3 = c3_numerator / c3_denominator;

    state.a3 = std::atan2(s3, c3) - state.a2.value();
    return true;
}


bool CalculateQ2(RobotStateInDevelopment& state, const Target& target, const RobotParameters& params)
{
    const float c1 = std::cos(state.a1.value());
    const float c2 = std::cos(state.a2.value());
    const float c4 = std::cos(state.a4.value());

    const float numerator = c4 * (target.p[2] - params.l4 * target.z[2]) - c1 * params.l3 * target.z[1];
    const float denominator = c1 * c2 * c4;

    if (denominator == 0.f && numerator != 0.f)
        return false;

    if (denominator == 0.f && numerator == 0.f) {
        state.q2 = 1.f;
        return true;
    }

    state.q2 = numerator / denominator;
    return true;
}


std::optional<RobotState> RobotInverseKinematics(const RobotParameters &params, const Frame &target)
{
    const Target t(target);
    RobotStateInDevelopment result;

    if (!CalculateA1(result, t, params))
        return std::nullopt;

    if (!CalculateA4(result, t, params))
        return std::nullopt;

    if (!CalculateA5(result, t, params))
        return std::nullopt;

    if (!CalculateA2(result, t, params))
        return std::nullopt;

    if (!CalculateA3(result, t, params))
        return std::nullopt;

    if (!CalculateQ2(result, t, params))
        return std::nullopt;

    auto s = result.ToRobotState();
    s.a1 = NormalizeAngle(s.a1);
    s.a2 = NormalizeAngle(s.a2);
    s.a3 = NormalizeAngle(s.a3);
    s.a4 = NormalizeAngle(s.a4);
    s.a5 = NormalizeAngle(s.a5);

    return s;
}


PossibleRobotState StatesForA1(const Target& target, const RobotParameters& params)
{
    const float numerator = target.p[0] - params.l4 * target.z[0];
    const float denominator = target.p[2] - params.l4 * target.z[2];

    if (denominator == 0.f && numerator != 0.f)
        return {PossibleRobotStateTypes::NoPossibleState};

    if (denominator == 0.f && numerator == 0.f) {
        return { PossibleRobotStateTypes::AnyStatePossible };
    }

    float v1 = std::atan(numerator / denominator);
    float v2 = v1 + glm::pi<float>();

    v1 = NormalizeAngle(v1);
    v2 = NormalizeAngle(v2);

    return { PossibleRobotStateTypes::TwoPossibleStates, v1, v2 };
}


PossibleRobotState StatesForA4(const RobotStateInDevelopment& state, const Target& target, const RobotParameters& params)
{
    const float c1 = std::cos(state.a1.value());
    const float s1 = std::sin(state.a1.value());

    const float v = c1 * target.z[0] - s1 * target.z[2];

    if (v < -1.f || v > 1.f)
        return { PossibleRobotStateTypes::NoPossibleState };

    if (v == 1.f)
        return { PossibleRobotStateTypes::OnePossibleState, glm::half_pi<float>() };

    if (v == -1.f)
        return { PossibleRobotStateTypes::OnePossibleState, 3.f * glm::half_pi<float>() };

    float v1 = std::asin(v);
    float v2 = glm::pi<float>() - v1;

    v1 = NormalizeAngle(v1);
    v2 = NormalizeAngle(v2);

    return { PossibleRobotStateTypes::TwoPossibleStates, v1, v2 };
}


PossibleRobotState StatesForA5(const RobotStateInDevelopment& state, const Target& target, const RobotParameters& params)
{
    const float s1 = std::sin(state.a1.value());
    const float c1 = std::cos(state.a1.value());

    const float c4 = std::cos(state.a4.value());

    const float s5_numerator = s1 * target.y[2] - c1 * target.y[0];
    const float s5_denominator = c4;

    const float c5_numerator = c1 * target.x[0] - s1 * target.x[2];
    const float c5_denominator = c4;

    if ((s5_denominator == 0.f && s5_numerator != 0.f) || (c5_denominator == 0.f && c5_numerator != 0.f))
        return { PossibleRobotStateTypes::NoPossibleState };

    if (s5_denominator == 0.f && s5_numerator == 0.f && c5_denominator == 0.f && c5_numerator == 0.f)
        return { PossibleRobotStateTypes::AnyStatePossible };

    if (s5_denominator == 0.f && s5_numerator == 0.f) {
        float v = std::acos(c5_numerator / c5_denominator);
        v = NormalizeAngle(v);
        return { PossibleRobotStateTypes::OnePossibleState, v };
    }

    if (c5_denominator == 0.f && c5_numerator == 0.f) {
        float v = std::asin(s5_numerator / s5_denominator);
        v = NormalizeAngle(v);
        return { PossibleRobotStateTypes::OnePossibleState, v };
    }

    const float s5 = s5_numerator / s5_denominator;
    const float c5 = c5_numerator / c5_denominator;

    float v = std::atan2(s5, c5);

    v = NormalizeAngle(v);

    return { PossibleRobotStateTypes::OnePossibleState, v };
}


PossibleRobotState StatesForA2(const RobotStateInDevelopment& state, const Target& target, const RobotParameters& params)
{
    const float c1 = std::cos(state.a1.value());
    const float s1 = std::sin(state.a1.value());

    const float c4 = std::cos(state.a4.value());
    const float s4 = std::sin(state.a4.value());

    const float numerator = -(c1 * c4 * (target.p[1] - params.l4 * target.z[1] - params.l1) + params.l3*(target.z[2] + s1*s4));
    const float denominator = c4 * (target.p[2] - params.l4 * target.z[2]) - c1*params.l3*target.z[1];

    if (numerator == 0.f && denominator == 0.f)
        return { PossibleRobotStateTypes::AnyStatePossible };

    if (numerator != 0.f && denominator == 0.f)
        return { PossibleRobotStateTypes::NoPossibleState };

    float v1 = std::atan(numerator / denominator);
    float v2 = v1 + glm::pi<float>();

    v1 = NormalizeAngle(v1);
    v2 = NormalizeAngle(v2);

    return { PossibleRobotStateTypes::TwoPossibleStates, v1, v2 };
}


PossibleRobotState StatesForA3(const RobotStateInDevelopment& state, const Target& target, const RobotParameters& params)
{
    const float c1 = std::cos(state.a1.value());
    const float s1 = std::sin(state.a1.value());

    const float c4 = std::cos(state.a4.value());
    const float s4 = std::sin(state.a4.value());

    const float s3_numerator = -target.z[1];
    const float s3_denominator = c4;

    const float c3_numerator = target.z[2] + s1 * s4;
    const float c3_denominator = c1*c4;

    if (s3_denominator == 0.f && s3_numerator != 0.f)
        return { PossibleRobotStateTypes::NoPossibleState };

    if (c3_denominator == 0.f && c3_numerator != 0.f)
        return { PossibleRobotStateTypes::NoPossibleState };

    if (s3_denominator == 0.f && s3_numerator == 0.f && c3_denominator == 0.f && c3_numerator == 0.f) {
        return { PossibleRobotStateTypes::AnyStatePossible };
    }

    if (s3_denominator == 0.f && s3_numerator == 0.f) {
        float v = std::acos(c3_numerator / c3_denominator);
        v = NormalizeAngle(v);
        return { PossibleRobotStateTypes::OnePossibleState, v };
    }

    if (c3_denominator == 0.f && c3_numerator == 0.f) {
        float v = std::asin(s3_numerator / s3_denominator);
        return { PossibleRobotStateTypes::OnePossibleState, v };
    }

    const float s3 = s3_numerator / s3_denominator;
    const float c3 = c3_numerator / c3_denominator;

    float v = std::atan2(s3, c3) - state.a2.value();
    v= NormalizeAngle(v);
    return { PossibleRobotStateTypes::OnePossibleState, v };
}


PossibleRobotState StatesForQ2(const RobotStateInDevelopment& state, const Target& target, const RobotParameters& params)
{
    const float c1 = std::cos(state.a1.value());
    const float c2 = std::cos(state.a2.value());
    const float c4 = std::cos(state.a4.value());

    const float numerator = c4 * (target.p[2] - params.l4 * target.z[2]) - c1 * params.l3 * target.z[1];
    const float denominator = c1 * c2 * c4;

    if (denominator == 0.f && numerator != 0.f)
        return { PossibleRobotStateTypes::NoPossibleState };

    if (denominator == 0.f && numerator == 0.f)
        return { PossibleRobotStateTypes::AnyStatePossible };

    float v = numerator / denominator;
    return { PossibleRobotStateTypes::OnePossibleState, v };
}


float AngleDist(const float a1, const float a2)
{
    const float bigger = std::max(a1, a2);
    const float smaller = std::min(a1, a2);

    const float d1 = bigger - smaller;
    const float d2 = glm::two_pi<float>() - bigger + smaller;

    return std::min(d1, d2);
}


std::optional<float> ChooseStateAngle(const PossibleRobotState& posStates, float prevState)
{
    switch (posStates.type) {
        case PossibleRobotStateTypes::OnePossibleState:
            return posStates.value1;

        case PossibleRobotStateTypes::TwoPossibleStates: {
            const float d1 = AngleDist(prevState, posStates.value1);
            const float d2 = AngleDist(prevState, posStates.value2);

            return d1 < d2 ? posStates.value1 : posStates.value2;
        }

        case PossibleRobotStateTypes::AnyStatePossible:
            return prevState;

        case PossibleRobotStateTypes::NoPossibleState:
            return std::nullopt;

        default:
            throw std::invalid_argument("Unknown possible robot state");
    }
}


std::optional<float> ChooseStateLength(const PossibleRobotState& posStates, float prevState)
{
    switch (posStates.type) {
        case PossibleRobotStateTypes::OnePossibleState:
            return posStates.value1;

        case PossibleRobotStateTypes::TwoPossibleStates: {
            const float d1 = std::abs(prevState - posStates.value1);
            const float d2 = std::abs(prevState - posStates.value2);

            return d1 < d2 ? posStates.value1 : posStates.value2;
        }

        case PossibleRobotStateTypes::AnyStatePossible:
            return prevState;

        case PossibleRobotStateTypes::NoPossibleState:
            return std::nullopt;

        default:
            throw std::invalid_argument("Unknown possible robot state");
    }
}


std::optional<RobotState> RobotInverseKinematics(
    const RobotParameters &params, const Frame &targetFrame, const RobotState &prevState
) {
    RobotStateInDevelopment state;
    Target target(targetFrame);

    auto posStates = StatesForA1(target, params);
    auto v = ChooseStateAngle(posStates, prevState.a1);
    if (!v)
        return std::nullopt;

    state.a1 = *v;

    posStates = StatesForA4(state, target, params);
    v = ChooseStateAngle(posStates, prevState.a4);
    if (!v)
        return std::nullopt;

    state.a4 = *v;

    posStates = StatesForA5(state, target, params);
    v = ChooseStateAngle(posStates, prevState.a5);
    if (!v)
        return std::nullopt;

    state.a5 = *v;

    posStates = StatesForA2(state, target, params);
    v = ChooseStateAngle(posStates, prevState.a2);
    if (!v)
        return std::nullopt;

    state.a2 = *v;

    posStates = StatesForA3(state, target, params);
    v = ChooseStateAngle(posStates, prevState.a3);
    if (!v)
        return std::nullopt;

    state.a3 = *v;

    posStates = StatesForQ2(state, target, params);
    v = ChooseStateLength(posStates, prevState.q2);
    if (!v)
        return std::nullopt;

    state.q2 = *v;

    return state.ToRobotState();
}
