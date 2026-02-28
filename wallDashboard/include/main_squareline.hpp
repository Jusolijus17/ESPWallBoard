#pragma once

#include <ESP323248S035.hpp>

// Include your SquareLine Studio UI files
// Make sure the path matches where you placed the ui files
#include "../ui/ui.h"

// View implementation that uses SquareLine Studio UI
class Main: public bsp::View {
public:
  Main() = default;
  ~Main() = default;

  bool init(lv_obj_t *root) override {
    // Initialize the SquareLine Studio UI
    // This will create all your screens and widgets
    ui_init();
    
    // Optional: If you want to load a specific screen
    // lv_scr_load(ui_Screen1);  // Replace ui_Screen1 with your screen name
    
    return true;
  }

  void update(msecu32_t const now) override {
    // Add any dynamic updates here
    // For example, updating labels, values, animations, etc.
    
    // Example:
    // lv_label_set_text_fmt(ui_Label1, "Time: %lu ms", now.count());
  }

  std::string title() override {
    return "SquareLine UI";
  }
};

Main root;
bsp::ESP323248S035C<Main> target(root);
