// Condensed illustration of the set-piece positioning work.
// The full robot code is intentionally not included. This file summarizes the
// logic shape for kickoff, corner kick, free kick, and goal-kick style placement.

#include <algorithm>
#include <cmath>

struct Pose2D {
    double x;
    double y;
    double theta;
};

struct FieldDimensions {
    double length;
    double width;
    double circleRadius;
    double penaltyAreaLength;
    double goalAreaLength;
    double goalWidth;
};

double cornerKickDirectionToOpponentBox(
    const FieldDimensions &field,
    double ballX,
    double ballY
) {
    const double boxCenterX = field.length / 2.0 - field.penaltyAreaLength / 2.0;
    const double boxCenterY = 0.0;
    return atan2(boxCenterY - ballY, boxCenterX - ballX);
}

Pose2D kickoffFormationSlot(
    const FieldDimensions &field,
    int tacticalSlotId,
    bool ourKickoff
) {
    const double safeHalfWidth = field.width / 2.0 - 0.7;
    const double readyRadius = std::max(field.circleRadius, 1.5);

    if (ourKickoff) {
        const double wideY = std::min(field.width * 0.31, safeHalfWidth);
        const double kickY = std::min(field.width * 0.06, safeHalfWidth);
        const double kickX = -std::max(0.5, readyRadius - 0.2);
        const double supportX = -(readyRadius + 0.10);
        const double lowSupportX = -(readyRadius + 0.60);
        const double backstopX = -field.length / 2.0 + field.penaltyAreaLength;

        switch (tacticalSlotId) {
            case 2: return {kickX, -kickY, 0.0};       // kickoff striker
            case 3: return {supportX, wideY, 0.0};     // wide-left support
            case 4: return {lowSupportX, -wideY, 0.0}; // wide-right support
            case 5: return {backstopX, 0.0, 0.0};      // backstop
            default: return {backstopX, 0.0, 0.0};
        }
    }

    const double defenseWideY = std::min(field.width * 0.24, safeHalfWidth);
    const double defenseColumnX = -std::max(field.circleRadius + 0.8, field.length * 0.18);
    const double frontGoalDefenderX = -field.length / 2.0 + field.penaltyAreaLength + 0.4;

    switch (tacticalSlotId) {
        case 2: return {defenseColumnX, 0.0, 0.0};
        case 3: return {defenseColumnX, defenseWideY, 0.0};
        case 4: return {defenseColumnX, -defenseWideY, 0.0};
        case 5: return {frontGoalDefenderX, 0.0, 0.0};
        default: return {frontGoalDefenderX, 0.0, 0.0};
    }
}

// Current direction of development:
// - Free kick: place support robots with spacing and rule-safe ball clearance.
// - Kickoff: stage striker/support/backstop roles before play resumes.
// - Corner kick: aim toward the opponent box instead of a blind forward kick.
// - Goal kick: organize defenders and restart positions before transition.
