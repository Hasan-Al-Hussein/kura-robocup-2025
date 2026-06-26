// Condensed illustration of my Adjust / crabwalk contribution.
// This is not the full KURA source tree. It is a portfolio-safe summary of
// the decision gates I worked on for ball approach, alignment, and final tuning.

#include <cmath>

enum class AdjustMode {
    Normal,
    Backup,
    Crabwalk,
    PenaltyStraight
};

struct AdjustInput {
    bool ballKnown;
    double ballRange;
    double targetRange;
    double ballYaw;
    double kickDirectionError;
    double robotX;
    double robotY;
    double fieldLength;
    double penaltyAreaLength;
    double goalWidth;
};

struct AdjustDecision {
    AdjustMode mode;
    double vx;
    double vy;
    double vtheta;
};

AdjustDecision chooseAdjustMotion(const AdjustInput &in)
{
    if (!in.ballKnown) {
        return {AdjustMode::Normal, 0.0, 0.0, 0.0};
    }

    const double crabExtra = 0.20;
    const double sideYawThreshold = 0.52; // about 30 degrees
    const double xAlongKickAxis = in.ballRange * cos(in.kickDirectionError);

    const bool ballInFront = xAlongKickAxis >= 0.0;
    const bool ballBehind = !ballInFront;
    const bool nearBall = in.ballRange < in.targetRange + crabExtra;
    const bool ballOnSide = fabs(in.ballYaw) > sideYawThreshold;

    const double penaltyStartX = in.fieldLength / 2.0 - in.penaltyAreaLength;
    const bool inPenaltyArea = in.robotX >= penaltyStartX;
    const bool alignedWithGoal = fabs(in.robotY) <= in.goalWidth / 2.0;

    if (ballBehind && xAlongKickAxis < -0.5) {
        // Back up first so the robot approaches the ball from a safer angle.
        return {AdjustMode::Backup, -0.35, 0.0, 0.0};
    }

    if (inPenaltyArea && alignedWithGoal && ballInFront) {
        // Avoid over-adjusting near goal; go straight when the shot lane is good.
        return {AdjustMode::PenaltyStraight, 0.30, 0.0, 0.0};
    }

    if (ballInFront && nearBall && ballOnSide && fabs(in.ballYaw) < 0.8) {
        // Side-shuffle without rotating the body: the crabwalk behavior.
        const double lateralDirection = in.ballYaw > 0.0 ? 1.0 : -1.0;
        return {AdjustMode::Crabwalk, 0.15, lateralDirection * 0.35, 0.0};
    }

    // Default behavior: continue normal approach and rotational adjustment.
    return {AdjustMode::Normal, 0.25, 0.0, in.ballYaw * 0.8};
}
