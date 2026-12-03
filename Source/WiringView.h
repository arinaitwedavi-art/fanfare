#pragma once

#include <JuceHeader.h>
#include "BoutiqueLookAndFeel.h"
#include "FanfareConstants.h"
#include "FanfareEngine.h"
#include "ThemeManager.h"

// WiringView - a Tier A patch view over the existing engine.
//
// The engine is 24 fixed channels, each with one input and one output. This
// view draws that as blocks and cables: hardware inputs on the left, the
// channels in the middle, FOH / IEM on the right. Dragging a cable re-points a
// channel's input or output. Two channels sharing an input is the split; the
// FOH bus is the sum. A real node graph (plugins feeding plugins) is a later
// engine change.
namespace Fanfare {

class WiringView : public juce::Component {
public:
  explicit WiringView(FanfareEngine &e, std::function<void()> close)
      : engine(e), onClose(std::move(close)) {
    setOpaque(true);
    setWantsKeyboardFocus(true);
    rebuildNodes();
  }

  void paint(juce::Graphics &g) override {
    const auto &t = ThemeManager::getInstance().active();
    auto full = getLocalBounds().toFloat();

    g.setColour(t.background);
    g.fillRoundedRectangle(full, 6.0f);
    g.setColour(t.hairlineStrong);
    g.drawRoundedRectangle(full.reduced(0.5f), 6.0f, 1.0f);

    // Header
    auto header = full.removeFromTop(46.0f);
    g.setColour(t.text);
    g.setFont(BoutiqueLookAndFeel::uiFont(15.0f, true));
    g.drawText("WIRING", (int)header.getX() + 16, (int)header.getY(),
               (int)header.getWidth() - 120, (int)header.getHeight(),
               juce::Justification::centredLeft, false);
    g.setColour(t.textDim);
    g.setFont(BoutiqueLookAndFeel::uiFont(11.0f, false));
    g.drawText("Drag a cable to re-patch. Shared input = split, FOH = sum.",
               (int)header.getX() + 96, (int)header.getY(),
               (int)header.getWidth() - 180, (int)header.getHeight(),
               juce::Justification::centredLeft, false);

    // Column labels
    g.setFont(BoutiqueLookAndFeel::uiFont(10.0f, true));
    g.setColour(t.textFaint);
    g.drawText("INPUTS", (int)inputX, (int)topY - 20, 120, 16,
               juce::Justification::centredLeft, false);
    g.drawText("CHANNELS", (int)channelX, (int)topY - 20, 240, 16,
               juce::Justification::centredLeft, false);
    g.drawText("OUTPUTS", (int)outputX, (int)topY - 20, 120, 16,
               juce::Justification::centredLeft, false);

    // Cables first, so nodes sit on top.
    for (int i = 0; i < (int)channels.size(); ++i)
      drawChannelCables(g, i, t);

    for (auto &n : inputNodes)
      drawNode(g, n, t, n.kind == NodeKind::Input && hoverInput == n.index);
    for (auto &n : outputNodes)
      drawNode(g, n, t, n.kind == NodeKind::Output && hoverOutput == n.index);
    for (auto &n : channels)
      drawNode(g, n, t, n.index == selectedChannel);

    // Drag cable preview
    if (dragging) {
      g.setColour(t.accent);
      juce::Path p;
      auto a = dragFrom;
      auto b = dragTo;
      p.startNewSubPath(a);
      p.cubicTo(a.x + 60.0f, a.y, b.x - 60.0f, b.y, b.x, b.y);
      g.strokePath(p, juce::PathStrokeType(2.0f));
      g.fillEllipse(b.x - 4.0f, b.y - 4.0f, 8.0f, 8.0f);
    }

    // Close button (bounds computed in rebuildNodes so hit-testing matches)
    const auto close = closeBtn;
    g.setColour(close.contains(getMouseXYRelative().toFloat()) ? t.panelAlt
                                                               : t.panel);
    g.fillRoundedRectangle(close, 3.0f);
    g.setColour(t.border);
    g.drawRoundedRectangle(close, 3.0f, 1.0f);
    g.setColour(t.textDim);
    g.setFont(BoutiqueLookAndFeel::uiFont(11.0f, false));
    g.drawText("CLOSE", close, juce::Justification::centred, false);
  }

  void resized() override {
    rebuildNodes();
  }

  void mouseDown(const juce::MouseEvent &e) override {
    const auto p = e.position;
    if (closeBtn.contains(p)) {
      if (onClose)
        onClose();
      return;
    }

    // Output port of a channel?
    for (auto &n : channels) {
      if (portOut(n.rect).getDistanceFrom(p) <= 12.0f) {
        dragging = true;
        dragIsInput = false;
        dragChannel = n.index;
        dragFrom = portOut(n.rect);
        dragTo = p;
        repaint();
        return;
      }
      if (portIn(n.rect).getDistanceFrom(p) <= 12.0f) {
        dragging = true;
        dragIsInput = true;
        dragChannel = n.index;
        dragFrom = portIn(n.rect);
        dragTo = p;
        repaint();
        return;
      }
    }

    // Click a channel to select it.
    for (auto &n : channels) {
      if (n.rect.contains(p)) {
        selectedChannel = n.index;
        repaint();
        return;
      }
    }
  }

  void mouseDrag(const juce::MouseEvent &e) override {
    if (!dragging)
      return;
    dragTo = e.position;
    hoverInput = -2;
    hoverOutput = -2;
    for (auto &n : inputNodes)
      if (n.rect.contains(e.position))
        hoverInput = n.index;
    for (auto &n : outputNodes)
      if (n.rect.contains(e.position))
        hoverOutput = n.index;
    repaint();
  }

  void mouseUp(const juce::MouseEvent &e) override {
    if (!dragging)
      return;
    dragging = false;

    if (dragChannel >= 0 && dragChannel < (int)channels.size()) {
      auto *slot = engine.getSlot(dragChannel);
      if (slot != nullptr) {
        if (dragIsInput) {
          for (auto &n : inputNodes) {
            if (n.rect.contains(e.position)) {
              slot->setInputChannelIndex(n.index);
              break;
            }
          }
        } else {
          for (auto &n : outputNodes) {
            if (n.rect.contains(e.position)) {
              slot->setOutputTarget(n.index);
              break;
            }
          }
          // Dropping on another channel makes it a subgroup target.
          for (auto &n : channels) {
            if (n.index != dragChannel && n.rect.contains(e.position)) {
              slot->setOutputTarget(n.index);
              break;
            }
          }
        }
      }
    }

    hoverInput = -2;
    hoverOutput = -2;
    rebuildNodes();
    repaint();
  }

private:
  enum class NodeKind { Input, Channel, Output };
  struct Node {
    juce::String label;
    juce::Rectangle<float> rect;
    NodeKind kind = NodeKind::Input;
    int index = -1;
  };

  static juce::Point<float> portIn(const juce::Rectangle<float> &r) {
    return {r.getX(), r.getCentreY()};
  }
  static juce::Point<float> portOut(const juce::Rectangle<float> &r) {
    return {r.getRight(), r.getCentreY()};
  }

  void rebuildNodes() {
    inputNodes.clear();
    outputNodes.clear();
    channels.clear();
    closeBtn = {getWidth() - 92.0f, 10.0f, 76.0f, 26.0f};

    const auto &t = ThemeManager::getInstance().active();
    juce::ignoreUnused(t);

    const int n = juce::jmin(FanfareConstants::kNumSlots, engine.getNumSlots());
    const float margin = 24.0f;
    const float headerH = 62.0f;
    const float footer = 20.0f;
    const float usableH = juce::jmax(120.0f, (float)getHeight() - headerH - footer);
    topY = headerH + 26.0f;

    inputX = margin;
    outputX = (float)getWidth() - margin - 132.0f;
    channelX = margin + 150.0f;

    const float colW = juce::jmax(150.0f,
                                  (outputX - 30.0f - channelX) / 4.0f);
    const float rowH = juce::jmin(64.0f, usableH / 6.0f);
    const int perCol = 6;
    const int rows = (n + perCol - 1) / perCol;

    // Collect the inputs actually in use, plus a MIDI-only pseudo input.
    juce::Array<int> usedInputs;
    usedInputs.add(-1);
    for (int i = 0; i < n; ++i) {
      auto *slot = engine.getSlot(i);
      if (slot == nullptr)
        continue;
      const int in = slot->getInputChannelIndex();
      if (!usedInputs.contains(in))
        usedInputs.add(in);
    }
    usedInputs.sort();

    const float inputGap = juce::jmin(52.0f, usableH / juce::jmax(1, usedInputs.size()));
    for (int k = 0; k < usedInputs.size(); ++k) {
      Node node;
      node.kind = NodeKind::Input;
      node.index = usedInputs[k];
      node.label = usedInputs[k] < 0 ? "MIDI only"
                                     : ("IN " + juce::String(usedInputs[k] + 1));
      node.rect = {inputX, topY + k * inputGap, 118.0f, 38.0f};
      inputNodes.push_back(node);
    }

    for (int i = 0; i < n; ++i) {
      auto *slot = engine.getSlot(i);
      if (slot == nullptr)
        continue;
      Node node;
      node.kind = NodeKind::Channel;
      node.index = i;
      juce::String name = slot->getName();
      node.label = (name.isEmpty() ? ("CH " + juce::String(i + 1))
                                   : name);
      const int col = i / perCol;
      const int row = i % perCol;
      node.rect = {channelX + col * colW, topY + row * rowH,
                   juce::jmin(140.0f, colW - 26.0f), 40.0f};
      channels.push_back(node);
    }

    juce::ignoreUnused(rows);

    const float outGap = juce::jmin(64.0f, usableH / 2.5f);
    Node foh;
    foh.kind = NodeKind::Output;
    foh.index = -1;
    foh.label = "FOH";
    foh.rect = {outputX, topY, 118.0f, 40.0f};
    outputNodes.push_back(foh);

    Node iem;
    iem.kind = NodeKind::Output;
    iem.index = -2; // sentinel: IEM only is visual; engine target stays -1
    iem.label = "IEM";
    iem.rect = {outputX, topY + outGap, 118.0f, 40.0f};
    outputNodes.push_back(iem);
  }

  void drawNode(juce::Graphics &g, const Node &n, const Theme &t,
                bool highlighted) const {
    auto r = n.rect;
    juce::Colour fill = t.panel;
    juce::Colour border = t.border;
    if (n.kind == NodeKind::Channel) {
      fill = t.panelAlt;
    } else if (n.kind == NodeKind::Output) {
      fill = t.panelAlt;
    }
    if (highlighted) {
      fill = fill.interpolatedWith(t.accent, 0.18f);
      border = t.accent;
    }
    g.setColour(fill);
    g.fillRoundedRectangle(r, 3.0f);
    g.setColour(border);
    g.drawRoundedRectangle(r, 3.0f, highlighted ? 1.5f : 1.0f);

    g.setColour(t.text);
    g.setFont(BoutiqueLookAndFeel::uiFont(11.5f, n.kind == NodeKind::Channel));
    g.drawFittedText(n.label, r.reduced(10.0f, 2.0f).toNearestInt(),
                     juce::Justification::centredLeft, 1, 0.72f);

    if (n.kind != NodeKind::Input) {
      g.setColour(t.accent.withAlpha(0.8f));
      g.fillEllipse(portIn(r).x - 4.0f, portIn(r).y - 4.0f, 8.0f, 8.0f);
    }
    if (n.kind != NodeKind::Output) {
      g.setColour(t.accent.withAlpha(0.8f));
      g.fillEllipse(portOut(r).x - 4.0f, portOut(r).y - 4.0f, 8.0f, 8.0f);
    }
  }

  void drawChannelCables(juce::Graphics &g, int channelIndex,
                         const Theme &t) const {
    if (channelIndex < 0 || channelIndex >= (int)channels.size())
      return;
    auto *slot = engine.getSlot(channelIndex);
    if (slot == nullptr)
      return;
    const auto &ch = channels[channelIndex];

    // Input cable
    const int in = slot->getInputChannelIndex();
    const Node *src = nullptr;
    for (auto &n : inputNodes)
      if (n.index == in)
        src = &n;
    if (src == nullptr && !inputNodes.empty())
      src = &inputNodes.front();
    if (src != nullptr)
      drawCable(g, portOut(src->rect), portIn(ch.rect), t.accent.withAlpha(0.55f));

    // Output cable(s)
    const int target = slot->getOutputTarget();
    if (target < 0) {
      // Normal: feeds both FOH and IEM.
      for (auto &n : outputNodes)
        drawCable(g, portOut(ch.rect), portIn(n.rect),
                  t.accent.withAlpha(0.45f));
    } else if (target >= 0 && target < (int)channels.size()) {
      drawCable(g, portOut(ch.rect), portIn(channels[target].rect),
                t.accent.withAlpha(0.45f));
    } else {
      // Direct hardware out: draw to the output column.
      if (!outputNodes.empty())
        drawCable(g, portOut(ch.rect), portIn(outputNodes.front().rect),
                  t.warn.withAlpha(0.55f));
    }
  }

  static void drawCable(juce::Graphics &g, juce::Point<float> a,
                        juce::Point<float> b, juce::Colour col) {
    juce::Path p;
    p.startNewSubPath(a);
    const float dx = juce::jmax(30.0f, std::abs(b.x - a.x) * 0.5f);
    p.cubicTo(a.x + dx, a.y, b.x - dx, b.y, b.x, b.y);
    g.setColour(col);
    g.strokePath(p, juce::PathStrokeType(1.6f, juce::PathStrokeType::curved,
                                         juce::PathStrokeType::rounded));
  }

  FanfareEngine &engine;
  std::function<void()> onClose;

  std::vector<Node> inputNodes, outputNodes, channels;
  juce::Rectangle<float> closeBtn;

  float inputX = 24.0f, channelX = 174.0f, outputX = 600.0f, topY = 88.0f;

  int selectedChannel = -1;
  int hoverInput = -2, hoverOutput = -2;

  bool dragging = false;
  bool dragIsInput = false;
  int dragChannel = -1;
  juce::Point<float> dragFrom, dragTo;

  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(WiringView)
};

} // namespace Fanfare
