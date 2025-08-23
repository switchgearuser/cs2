struct Esp {
  bool master = true;

  bool ignore_team = true;
  
  bool spotted = false;

  bool box = true;
  int box_color[3] = {255, 0, 50};
  
  bool health_bar = true;
  bool health_text = false;
  
  bool name = true;

  bool weapon_name = false;
  
  bool skeleton = false;
  int skeleton_color[3] = {255, 255, 255};

  bool head_dot = false;
  bool head_dot_fill = true;
  bool cat_ears = false;
  int head_dot_color[3] = {255, 255, 255};
  
  bool snap_lines = false;
  int snap_lines_color[3] = {0, 255, 50};

  // NEW: show distance text near ESP box/name
  bool distance = false;
};

struct Visuals {
  bool crosshair = false;
  int crosshair_color[3] = {0, 255, 50};

  bool visualize_recoil = true;
  bool sniper_only = true;

  bool fps = false;
};

struct Aim {
  bool master = false;

  bool ignore_team = true;
  bool spotted = false;

  float fov = 90;
  bool show_fov = false;

  // NEW: FOV circle appearance
  int fov_color[3] = {255, 255, 255};
  int fov_thickness = 1;

  bool snap_lines = true;
  int snap_lines_color[3] = {255, 255, 0};
  
  char key = 'c';

  bool recoil = true;

  bool auto_shoot = false;

  // NEW: aim smoothing (0 = off, higher = slower)
  float smoothing = 0.0f;

  // NEW: target bone index (default head = 6)
  int target_bone = 6;
};

struct Config {
  Esp esp;
  Visuals visuals;
  Aim aim;
};

inline Config config;
