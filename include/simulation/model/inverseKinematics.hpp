#pragma once

#include "robotParameters.hpp"
#include "robotState.hpp"
#include "frame.hpp"

#include <optional>


std::optional<RobotState> RobotInverseKinematics(const RobotParameters& params, const Frame& target);

std::optional<RobotState> RobotInverseKinematics(const RobotParameters& params, const Frame& targetFrame, const RobotState& prevState);
