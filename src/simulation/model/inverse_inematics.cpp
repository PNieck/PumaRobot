#include <simulation/model/inverse_kinematics.hpp>

#include <numbers>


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
    float numerator = target.p[1] - params.l4 * target.x[1];
    float denominator = target.p[0] - params.l4 * target.x[0];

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
    float c1 = std::cos(state.a1.value());
    float s1 = std::sin(state.a1.value());

    float v = c1 * target.x[1] - s1 * target.x[0];

    if (v < -1.f || v > 1.f)
        return false;

    state.a4 = std::asin(v);
    return true;
}


#include <iostream>


bool CalculateA5(RobotStateInDevelopment& state, const Target& target, const RobotParameters& params)
{
    float s1 = std::sin(state.a1.value());
    float c1 = std::cos(state.a1.value());

    float c4 = std::cos(state.a4.value());

    float s5_numerator = s1 * target.z[0] - c1 * target.z[1];
    float s5_denominator = c4;

    float c5_numerator = c1 * target.y[1] - s1 * target.y[0];
    float c5_denominator = c4;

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

    float s5 = s5_numerator / s5_denominator;
    float c5 = c5_numerator / c5_denominator;

    state.a5 = std::atan2(s5, c5);
    return true;
}


bool CalculateA2(RobotStateInDevelopment& state, const Target& target, const RobotParameters& params)
{
    float c1 = std::cos(state.a1.value());
    float s1 = std::sin(state.a1.value());

    float c4 = std::cos(state.a4.value());
    float s4 = std::sin(state.a4.value());

    float numerator = -(c1 * c4 * (target.p[2] - params.l4 * target.x[2] - params.l1) + params.l3*(target.x[0] + s1*s4));
    float denominator = c4 * (target.p[0] - params.l4 * target.x[0]) - c1*params.l3*target.x[2];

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
    float c1 = std::cos(state.a1.value());
    float s1 = std::sin(state.a1.value());

    float c4 = std::cos(state.a4.value());
    float s4 = std::sin(state.a4.value());

    float s3_numerator = -target.x[2];
    float s3_denominator = c4;

    float c3_numerator = target.x[0] + s1 * s4;
    float c3_denominator = c1*c4;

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

    float s3 = s3_numerator / s3_denominator;
    float c3 = c3_numerator / c3_denominator;

    state.a3 = std::atan2(s3, c3) - state.a2.value();
    return true;
}


bool CalculateQ2(RobotStateInDevelopment& state, const Target& target, const RobotParameters& params)
{
    float c1 = std::cos(state.a1.value());
    float c2 = std::cos(state.a2.value());
    float c4 = std::cos(state.a4.value());

    float numerator = c4 * (target.p[0] - params.l4 * target.x[0]) - c1 * params.l3 * target.x[2];
    float denominator = c1 * c2 * c4;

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
    Target t(target);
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

    return result.ToRobotState();
}