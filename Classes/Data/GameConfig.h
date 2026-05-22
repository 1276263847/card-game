#pragma once

namespace GameConfig {

// Design resolution
constexpr float DESIGN_WIDTH = 1080.0f;
constexpr float DESIGN_HEIGHT = 2080.0f;

// Background split ratio (hand = bottom 22%, board = top 78%)
constexpr float HAND_BG_RATIO = 0.22f;

// Board layout (3 columns × 5 rows, vertical cascade)
constexpr int   BOARD_COLS = 3;
constexpr int   BOARD_ROWS = 5;
constexpr int   BOARD_CARD_COUNT = 15;
constexpr float BOARD_START_X = 260.0f;
constexpr float BOARD_COL_SPACING = 280.0f;
constexpr float BOARD_TOP_Y = 1700.0f;
constexpr float BOARD_CASCADE_OFFSET = 70.0f;
constexpr float BOARD_CARD_SCALE = 0.9f;

// Reserve pile (left side, tight horizontal stack)
constexpr float RESERVE_BASE_X = 60.0f;
constexpr float RESERVE_BASE_Y = 200.0f;
constexpr float RESERVE_X_STEP = 2.0f;
constexpr float RESERVE_CARD_SCALE = 0.9f;

// Discard pile (right side)
constexpr float DISCARD_X = 1020.0f;
constexpr float DISCARD_Y = 200.0f;

// Card base z-order ranges
constexpr int ZORDER_BOARD_BASE = 0;
constexpr int ZORDER_RESERVE_BASE = 50;
constexpr int ZORDER_DISCARD_BASE = 100;

// Animation durations (seconds)
constexpr float ANIM_DEAL_DELAY = 0.08f;
constexpr float ANIM_DEAL_FADE = 0.2f;
constexpr float ANIM_DEAL_MOVE = 0.3f;
constexpr float ANIM_RESERVE_DELAY = 0.02f;
constexpr float ANIM_RESERVE_FADE = 0.12f;
constexpr float ANIM_MATCH_MOVE = 0.35f;
constexpr float ANIM_DRAW_MOVE = 0.45f;
constexpr float ANIM_UNDO_MOVE = 0.35f;
constexpr float ANIM_UNDO_RESERVE = 0.4f;
constexpr float ANIM_FLIP_HALF = 0.15f;
constexpr float ANIM_MIDAIR_FLIP_DELAY = 0.1f;
constexpr float ANIM_AUTOFLIP_DELAY = 0.2f;

// Colors
constexpr int BG_BOARD_R = 210;
constexpr int BG_BOARD_G = 180;
constexpr int BG_BOARD_B = 140;
constexpr int BG_HAND_R = 75;
constexpr int BG_HAND_G = 0;
constexpr int BG_HAND_B = 130;

} // namespace GameConfig
