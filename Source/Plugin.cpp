#include <juce_audio_utils/juce_audio_utils.h>
using namespace juce;
static const char* PF_GROUPS[] = {"Coins","Power ups","Hits","Defeat","Level clear","Flying and racing","Blades and blasters","Puzzle","Sports"};
static const char* PF_DATA[] = {
R"(Golden Ping|0|19 24 24 24|70
Ruby Ring|1|12 16 19 24|45
Pocket Change|0|24 . 31 31|55 duty=.25
Treasure Twinkle|1|24 31 28 36 31 40|40 echo=.4
Bonus Cherry|0|7 19 14 26|60
Star Token|3|28 33 40 40|65 fm=1 ratio=3)",
R"(Mega Growth|0|0 4 7 2 6 9 4 8 11 16|45
Super Sprout|1|0 7 12 2 9 14 4 11 16|50
Sprout Surprise|0|-5 . 0 . 4 . 9 12|75 duty=.125
Turbo Heart|0|12 19 24 12 19 24 28 31|40
Shield Up|2|0 12 1 13 2 14 3 15 7 19|35 cut=5000
Rainbow Rush|0|12 16 19 24 12 16 19 24 14 17 21 26|55)",
R"(Block Bonk|1|-7 -14|60 sw=-90
Shell Smack|0|5 -7 12|35 duty=.125
Brick Breaker|4|0 -12 -24|50 cut=2500
Boing Bumper|1|-12|240 sw=90
Ouch Pixel|2|7 1 -5|55 crush=.4
Boss Wallop|4|-12 -19 -24 -24|80 cut=900 res=.7)",
R"(Last Life|0|12 . 11 . 10 . 9 9 9|110
Game Over Gloom|1|7 3 0 -5 -9 -12|170
Down the Pit|0|24|700 sw=-55
Battery Flat|2|0 -1 -2 -3 -4 -5 -6 -7|90 crush=.5
Ghost Gulp|3|12 7 10 5 8 3 6 1|60 sw=-30
Meltdown|4|12 7 2 -3 -8|130 lrate=14 ldepth=.6 ltarget=2)",
R"(Flag Raised|0|0 4 7 12 16 19 24 . 19 24 24 24|85
Stage Cleared|0|7 7 7 . 12 . 16 19 19 19|95 duty=.25
Castle Fanfare|2|0 . 0 0 5 . 7 . 12 12 12|100 cut=4000
Warp Door|1|0 5 10 3 8 13 6 11 16 9 14 19|40 echo=.5
Perfect Score|0|12 14 16 17 19 21 23 24 . 24 24|60
Secret Found|1|19 18 15 9 8 16 20 24|110)",
R"(Jetpack Puff|4|0 0 0 0|120 cut=1400 lrate=18 ldepth=.7 ltarget=1
Feather Glide|1|12 14 16 19|90 lrate=9 ldepth=.3 echo=.4
Sky Hop|0|0|220 sw=60 duty=.25
Bike Revving|2|-24 -22 -19 -15 -12 -12|110 cut=1800 lrate=28 ldepth=.6 ltarget=2
Nitro Boost|2|-12 -5 0 7 12|100 sw=20 crush=.3
Skid Marks|4|24 23 22 21|80 cut=6000 res=.9)",
R"(Ninja Swish|4|36 24 12|40 cut=7000 res=.8
Fruit Splice|4|24 36 . 12|35 cut=4500 res=.9
Plasma Pew|0|36|180 sw=-190 duty=.25
Spread Shot|0|31 19 31 19 31 19|30 sw=-80
Duck Hunter Pop|4|0 12 . -12|45 cut=3000
Laser Bloom|2|24 36 28 40|50 sw=-70 echo=.4)",
R"(Falling Shapes|0|4 -1 0 2 0 -1|95
Line Vanish|1|12 24 13 25 14 26 15 27|30
Candy Cascade|3|12 16 19 23 24 28 31 35|55 echo=.45 fm=.5 ratio=4
Triple Match|0|12 . 17 . 24 24|65
Tile Rotate|0|7 14|35 duty=.125
Combo Crazy|1|0 3 6 9 12 15 18 21 24|35)",
R"(Starting Gun Beeps|0|7 . . 7 . . 19 19 19|90
Medal Moment|2|0 4 7 . 7 12 12 12|130 cut=3500
Record Broken|0|12 19 12 19 24 31 24 31|45
Referee Whistle|3|36 36 36 36|90 lrate=30 ldepth=.4 ltarget=2
Crowd Roar|4|12 12 12 12 12|200 cut=1200 atk=.3 dec=.6
Hurdle Jump|1|0|180 sw=45)"
};
struct PFParam { const char* id; const char* label; float lo, hi, def, step; const char* choices; };
enum { WAVE, DUTY, TUNE, SW, SPEED, OSC2, DET, FM, RATIO, CUT, RES, CRUSH, ATK, DEC, LRATE, LDEPTH, LTARGET, GDIV, GDEPTH, BPM, ECHO, VOL, COUNT };
static const PFParam PF[COUNT] = {
 {"wave","Wave",0,4,0,1,"Pulse,Tri,Saw,Sine,Noise"},{"duty","Width",.05f,.5f,.5f},{"tune","Tune",-24,24,0,1},{"sw","Sweep",-200,100,0},{"speed","Speed",.25f,3,1},
 {"osc2","Osc 2",0,1,0},{"det","Detune",0,12,.1f},{"fm","FM depth",0,8,0},{"ratio","FM ratio",.5f,8,2},{"cut","Cutoff",100,12000,12000},{"res","Resonance",0,.95f,.2f},
 {"crush","Crush",0,.95f,0},{"atk","Attack",.002f,.5f,.002f},{"dec","Release",.01f,1,.12f},{"lrate","LFO rate",.5f,40,6},{"ldepth","LFO depth",0,1,0},
 {"ltarget","LFO to",0,2,0,1,"Pitch,Volume,Filter"},{"gdiv","Gate",0,6,0,1,"1/1,1/2,1/4,1/8,1/16,1/32,1/64"},{"gdepth","Gate depth",0,1,0},
 {"bpm","BPM",60,220,140,1},{"echo","Echo",0,.7f,.15f},{"vol","Volume",0,1,.7f}};

struct PFPreset { String name, settings; int group = 0, wave = 0; float step = .07f; std::vector<int> seq; };
static std::vector<PFPreset> pfLoadPresets() {
  std::vector<PFPreset> out;
  for (int g = 0; g < 9; ++g)
    for (auto& line : StringArray::fromLines(PF_DATA[g])) {
      auto f = StringArray::fromTokens(line, "|", ""); if (f.size() < 4) continue;
      PFPreset p; p.group = g; p.name = f[0]; p.wave = f[1].getIntValue();
      for (auto& s : StringArray::fromTokens(f[2], " ", "")) p.seq.push_back(s == "." ? -999 : s.getIntValue());
      p.step = f[3].getFloatValue() / 1000; p.settings = f[3].fromFirstOccurrenceOf(" ", false, false); out.push_back(p);
    }
  return out;
}
struct PFVoice { bool active = false, held = false; int midi = -1, preset = 0, note = 0; int64 n = 0; float semi = 0, ph = 0, p2 = 0, mp = 0, np = 0, nv = 0, lo = 0, band = 0, x = 0, hc = 0, glide = 0; };

class PFProcessor : public AudioProcessor {
public:
  const std::vector<PFPreset> presets = pfLoadPresets();
  AudioProcessorValueTreeState state;
  MidiKeyboardState keys;
  std::atomic<int> current { 0 }, pending { 0 };   // pending: 1 = play, 2 = stop
  std::atomic<float> scope[128] {};

  static AudioProcessorValueTreeState::ParameterLayout layout() {
    AudioProcessorValueTreeState::ParameterLayout l;
    for (auto& d : PF) {
      if (d.choices) l.add(std::make_unique<AudioParameterChoice>(ParameterID{d.id,1}, d.label, StringArray::fromTokens(d.choices, ",", ""), (int) d.def));
      else l.add(std::make_unique<AudioParameterFloat>(ParameterID{d.id,1}, d.label, NormalisableRange<float>(d.lo, d.hi, d.step), d.def));
    }
    l.add(std::make_unique<AudioParameterBool>(ParameterID{"loop",1}, "Loop", false));
    return l;
  }
  PFProcessor() : AudioProcessor(BusesProperties().withOutput("Out", AudioChannelSet::stereo(), true)), state(*this, nullptr, "FORGE", layout()) {}

  void setValue(const String& id, float v) { if (auto* p = state.getParameter(id)) p->setValueNotifyingHost(p->convertTo0to1(v)); }
  void loadPreset(int i) {
    current = i; const auto& s = presets[(size_t) i];
    for (int k = 0; k < VOL; ++k) setValue(PF[k].id, PF[k].def);
    setValue("wave", (float) s.wave);
    for (auto& t : StringArray::fromTokens(s.settings, " ", ""))
      setValue(t.upToFirstOccurrenceOf("=", false, false), t.fromFirstOccurrenceOf("=", false, false).getFloatValue());
  }
  void mutate() {
    Random r; auto f = [&r](float a, float b) { return a + r.nextFloat() * (b - a); };
    setValue("tune", std::round(f(-12, 12))); setValue("speed", f(.5f, 2)); setValue("duty", f(.1f, .5f));
    setValue("fm", r.nextBool() ? 0.f : f(0, 4)); setValue("sw", f(-40, 40)); setValue("crush", f(0, .5f)); setValue("echo", f(0, .5f));
  }

  float renderVoice(PFVoice& v, const float* P, double sr, float bpm, bool loop) {
    const auto& s = presets[(size_t) v.preset];
    const float step = s.step / P[SPEED], body = s.seq.size() * step;
    float t = (float) (v.n / sr);
    if (t >= body + P[DEC]) {
      if (loop && v.held) { v.n = 0; t = 0; }
      else if (t > body + P[DEC] + .05f) { v.active = false; return 0; }
    }
    ++v.n;
    const int q = s.seq[(size_t) jmin((int) s.seq.size() - 1, (int) (t / step))];
    if (q != -999) v.note = q;
    const float lfo = std::sin(6.2832f * P[LRATE] * t) * P[LDEPTH]; const int target = (int) P[LTARGET];
    const float pitch = v.note + v.semi + P[TUNE] + P[SW] * jmin(t, body) + (target == 0 ? lfo * 7 : 0);
    const float f = jmin(12000.f, 130.81f * std::pow(2.f, pitch / 12));
    const float rate = (float) sr;
    v.mp += f * P[RATIO] / rate; v.mp -= std::floor(v.mp);
    const float fm = std::sin(6.2832f * v.mp) * P[FM] * .16f;
    v.ph += f / rate; v.ph -= std::floor(v.ph);
    v.p2 += f * std::pow(2.f, P[DET] / 12) / rate; v.p2 -= std::floor(v.p2);
    v.np += f * 8 / rate; if (v.np >= 1) { v.np -= std::floor(v.np); v.nv = noise.nextFloat() * 2 - 1; }
    auto osc = [&](float phase) {
      float x = phase + fm; x -= std::floor(x);
      switch ((int) P[WAVE]) { case 0: return x < P[DUTY] ? 1.f : -1.f; case 1: return 4 * std::abs(x - .5f) - 1; case 2: return 2 * x - 1; case 3: return std::sin(6.2832f * x); default: return v.nv; }
    };
    float x = (osc(v.ph) + osc(v.p2) * P[OSC2]) / (1 + P[OSC2]);
    const float cut = jlimit(40.f, 7000.f, P[CUT] * (target == 2 ? std::pow(2.f, lfo * 3) : 1.f));
    const float g = 2 * std::sin(3.1416f * cut / (rate * 2)), damp = 1 - P[RES] * .95f;
    for (int i = 0; i < 2; ++i) { v.lo += g * v.band; v.band += g * (x - v.lo - damp * v.band); }
    if (P[CUT] < 11900 || target == 2) x = v.lo;
    if (--v.hc <= 0) { v.x = x; v.hc += 1 + P[CRUSH] * 24; }
    x = v.x; if (P[CRUSH] > 0) { const float b = std::pow(2.f, 8 - P[CRUSH] * 6); x = std::round(x * b) / b; }
    float goal = 0;
    if (q != -999 && t < body + P[DEC]) goal = t < body ? jmin(1.f, t / P[ATK]) : jmax(0.f, 1 - (t - body) / P[DEC]);
    v.glide += .02f * (goal - v.glide);
    const float gate = 240 / bpm / (float) (1 << (int) P[GDIV]);
    const float chop = std::fmod(t, gate) / gate < .5f ? 1.f : 1 - P[GDEPTH];
    return x * v.glide * chop * (target == 1 ? 1 - std::abs(lfo) : 1.f) * .45f;
  }

  void startVoice(int midi, float semi, bool fromPad) {
    PFVoice* v = &voices[0];
    for (auto& c : voices) { if (! c.active) { v = &c; break; } if (c.n > v->n) v = &c; }
    if (fromPad) { for (auto& c : voices) c.active = false; v = &voices[0]; }
    *v = PFVoice(); v->active = v->held = true; v->midi = midi; v->semi = semi; v->preset = current;
  }
  void prepareToPlay(double sr, int) override { echo.assign((size_t) (sr * .14), 0.f); echoPos = 0; for (auto& v : voices) v.active = false; }
  void releaseResources() override {}
  void processBlock(AudioBuffer<float>& buf, MidiBuffer& midi) override {
    ScopedNoDenormals nd; buf.clear();
    float P[COUNT]; for (int k = 0; k < COUNT; ++k) P[k] = state.getRawParameterValue(PF[k].id)->load();
    const bool loop = state.getRawParameterValue("loop")->load() > .5f;
    float bpm = P[BPM];
    if (auto* head = getPlayHead()) if (auto pos = head->getPosition()) if (auto b = pos->getBpm()) bpm = (float) *b;
    keys.processNextMidiBuffer(midi, 0, buf.getNumSamples(), true);
    const int request = pending.exchange(0);
    if (request == 1) startVoice(-1, 0, true);
    if (request == 2) for (auto& v : voices) v.active = false;
    for (const auto meta : midi) {
      const auto m = meta.getMessage();
      if (m.isNoteOn()) startVoice(m.getNoteNumber(), (float) (m.getNoteNumber() - 60), false);
      else if (m.isNoteOff()) for (auto& v : voices) if (v.midi == m.getNoteNumber()) v.held = false;
    }
    float peak = 0;
    for (int i = 0; i < buf.getNumSamples(); ++i) {
      float x = 0; for (auto& v : voices) if (v.active) x += renderVoice(v, P, getSampleRate(), bpm, loop);
      x += echo[echoPos] * P[ECHO]; echo[echoPos] = x; echoPos = (echoPos + 1) % echo.size();
      const float out = std::tanh(x * 1.3f) * P[VOL];
      for (int c = 0; c < buf.getNumChannels(); ++c) buf.setSample(c, i, out);
      peak = jmax(peak, std::abs(out));
    }
    scope[scopePos] = peak; scopePos = (scopePos + 1) % 128;
  }

  void exportWav(const File& file) {
    float P[COUNT]; for (int k = 0; k < COUNT; ++k) P[k] = state.getRawParameterValue(PF[k].id)->load();
    PFVoice v; v.active = true; v.preset = current;
    const double sr = 44100; const auto& s = presets[(size_t) v.preset];
    const int total = (int) (sr * (s.seq.size() * s.step / P[SPEED] + P[DEC] + 1));
    AudioBuffer<float> b(1, total); std::vector<float> d((size_t) (sr * .14), 0.f); size_t pos = 0;
    for (int i = 0; i < total; ++i) {
      float x = v.active ? renderVoice(v, P, sr, P[BPM], false) : 0.f;
      x += d[pos] * P[ECHO]; d[pos] = x; pos = (pos + 1) % d.size();
      b.setSample(0, i, std::tanh(x * 1.3f) * P[VOL]);
    }
    file.deleteFile(); WavAudioFormat wav;
    if (auto stream = file.createOutputStream())
      if (auto* w = wav.createWriterFor(stream.get(), sr, 1, 16, {}, 0)) {
        stream.release(); std::unique_ptr<AudioFormatWriter> writer(w); writer->writeFromAudioSampleBuffer(b, 0, total);
      }
  }

  ValueTree snapshot() { auto t = state.copyState(); t.setProperty("preset", current.load(), nullptr); return t; }
  void restore(const ValueTree& t) { current = jlimit(0, (int) presets.size() - 1, (int) t["preset"]); state.replaceState(t.createCopy()); }
  void getStateInformation(MemoryBlock& m) override { if (auto x = snapshot().createXml()) copyXmlToBinary(*x, m); }
  void setStateInformation(const void* data, int size) override { if (auto x = getXmlFromBinary(data, size)) restore(ValueTree::fromXml(*x)); }
  const String getName() const override { return "Pixel Forge"; }
  bool acceptsMidi() const override { return true; }
  bool producesMidi() const override { return false; }
  double getTailLengthSeconds() const override { return 2; }
  int getNumPrograms() override { return 1; }
  int getCurrentProgram() override { return 0; }
  void setCurrentProgram(int) override {}
  const String getProgramName(int) override { return {}; }
  void changeProgramName(int, const String&) override {}
  bool hasEditor() const override { return true; }
  AudioProcessorEditor* createEditor() override;
private:
  PFVoice voices[8]; Random noise; std::vector<float> echo; size_t echoPos = 0; int scopePos = 0;
};

static const Colour PF_INK(0xff151136), PF_RED(0xffff4d5e), PF_YELLOW(0xffffe03d), PF_MINT(0xff7dffb2), PF_BLUE(0xff3b5bff), PF_LIME(0xffb9f26b);

struct PFLook : LookAndFeel_V4 {
  void drawRotarySlider(Graphics& g, int x, int y, int w, int h, float pos, float start, float end, Slider&) override {
    const float r = jmin(w, h) * .44f, cx = x + w * .5f, cy = y + h * .5f, a = start + pos * (end - start);
    g.setColour(PF_INK); g.fillEllipse(cx - r, cy - r, r * 2, r * 2);
    g.setColour(PF_BLUE); g.fillEllipse(cx - r + 4, cy - r + 4, r * 2 - 8, r * 2 - 8);
    g.setColour(Colours::white); g.drawLine(cx, cy, cx + std::sin(a) * r * .8f, cy - std::cos(a) * r * .8f, 4);
  }
};

class PFEditor : public AudioProcessorEditor, private Timer {
  PFProcessor& p; PFLook look;
  MidiKeyboardComponent keyboard;
  ComboBox groups; TextButton playButton { "Play" }, stopButton { "Stop" }, dice { "Mutate" }, save { "Save preset" }, wav { "Export WAV" };
  ToggleButton loop { "Loop" };
  OwnedArray<TextButton> pads; OwnedArray<Slider> knobs; OwnedArray<ComboBox> boxes; std::vector<Component*> controls;
  OwnedArray<AudioProcessorValueTreeState::SliderAttachment> knobLinks; OwnedArray<AudioProcessorValueTreeState::ComboBoxAttachment> boxLinks;
  std::unique_ptr<AudioProcessorValueTreeState::ButtonAttachment> loopLink;
  std::unique_ptr<FileChooser> chooser;
  Array<File> saves;

  File saveFolder() { auto f = File::getSpecialLocation(File::userApplicationDataDirectory).getChildFile("PixelForge"); f.createDirectory(); return f; }
  void showPads() {
    pads.clear(); const int group = groups.getSelectedId() - 1;
    auto add = [this](const String& name, std::function<void()> action) {
      auto* b = pads.add(new TextButton(name)); b->onClick = action; addAndMakeVisible(b);
    };
    if (group < 9) {
      for (int i = 0; i < (int) p.presets.size(); ++i)
        if (p.presets[(size_t) i].group == group) add(p.presets[(size_t) i].name, [this, i] { p.loadPreset(i); p.pending = 1; });
    } else {
      saves = saveFolder().findChildFiles(File::findFiles, false, "*.pfg");
      for (int i = 0; i < jmin(12, saves.size()); ++i) { const File f = saves[i];
        add(f.getFileNameWithoutExtension(), [this, f] { if (auto x = parseXML(f)) { p.restore(ValueTree::fromXml(*x)); p.pending = 1; } }); }
    }
    resized();
  }
public:
  PFEditor(PFProcessor& pr) : AudioProcessorEditor(pr), p(pr), keyboard(pr.keys, MidiKeyboardComponent::horizontalKeyboard) {
    look.setColour(TextButton::buttonColourId, Colours::white); look.setColour(TextButton::textColourOffId, PF_INK);
    look.setColour(ComboBox::backgroundColourId, Colours::white); look.setColour(ComboBox::textColourId, PF_INK); look.setColour(ComboBox::arrowColourId, PF_INK);
    look.setColour(PopupMenu::backgroundColourId, Colours::white); look.setColour(PopupMenu::textColourId, PF_INK); look.setColour(PopupMenu::highlightedBackgroundColourId, PF_BLUE);
    look.setColour(ToggleButton::textColourId, PF_INK); look.setColour(ToggleButton::tickColourId, PF_INK); look.setColour(ToggleButton::tickDisabledColourId, PF_INK);
    setLookAndFeel(&look);
    for (auto* c : std::initializer_list<Component*>{&keyboard, &groups, &playButton, &stopButton, &dice, &save, &wav, &loop}) addAndMakeVisible(c);
    for (int i = 0; i < 9; ++i) groups.addItem(PF_GROUPS[i], i + 1);
    groups.addItem("My saves", 10);
    groups.setSelectedId(p.presets[(size_t) p.current.load()].group + 1, dontSendNotification);
    groups.onChange = [this] { showPads(); };
    playButton.onClick = [this] { p.pending = 1; }; stopButton.onClick = [this] { p.pending = 2; }; dice.onClick = [this] { p.mutate(); p.pending = 1; };
    save.onClick = [this] {
      auto file = saveFolder().getNonexistentChildFile(p.presets[(size_t) p.current.load()].name + " mine", ".pfg");
      if (auto x = p.snapshot().createXml()) x->writeTo(file);
      groups.setSelectedId(10, dontSendNotification); showPads();
    };
    wav.onClick = [this] {
      chooser = std::make_unique<FileChooser>("Export WAV", File(), "*.wav");
      chooser->launchAsync(FileBrowserComponent::saveMode | FileBrowserComponent::warnAboutOverwriting,
        [this](const FileChooser& c) { if (c.getResult() != File()) p.exportWav(c.getResult().withFileExtension("wav")); });
    };
    loopLink = std::make_unique<AudioProcessorValueTreeState::ButtonAttachment>(p.state, "loop", loop);
    for (auto& d : PF) {
      if (d.choices) {
        auto* b = boxes.add(new ComboBox()); b->addItemList(StringArray::fromTokens(d.choices, ",", ""), 1);
        boxLinks.add(new AudioProcessorValueTreeState::ComboBoxAttachment(p.state, d.id, *b)); controls.push_back(b);
      } else {
        auto* s = knobs.add(new Slider(Slider::RotaryHorizontalVerticalDrag, Slider::NoTextBox));
        knobLinks.add(new AudioProcessorValueTreeState::SliderAttachment(p.state, d.id, *s)); s->setPopupDisplayEnabled(true, false, this); controls.push_back(s);
      }
      addAndMakeVisible(controls.back());
    }
    setSize(900, 700); showPads(); startTimerHz(30);
  }
  ~PFEditor() override { setLookAndFeel(nullptr); }
  void timerCallback() override { repaint(0, 0, getWidth(), 170); }
  void paint(Graphics& g) override {
    g.fillAll(PF_RED);
    g.setFont(Font(FontOptions(34.f, Font::bold))); g.setColour(PF_INK); g.drawText("PIXEL FORGE", 23, 11, 300, 40, Justification::centredLeft);
    g.setColour(PF_YELLOW); g.drawText("PIXEL FORGE", 20, 8, 300, 40, Justification::centredLeft);
    g.setColour(PF_INK); g.fillRoundedRectangle(16, 54, 868, 112, 12);
    g.setColour(PF_LIME); g.fillRoundedRectangle(26, 64, 848, 68, 4);
    g.setColour(PF_INK);
    for (int i = 0; i < 128; ++i) { const float h = p.scope[i].load() * 60 + 2; g.fillRect(30 + i * 6.6f, 98 - h / 2, 4.f, h); }
    g.setColour(PF_LIME); g.setFont(Font(FontOptions(18.f, Font::bold)));
    g.drawText(p.presets[(size_t) p.current.load()].name, 26, 136, 848, 26, Justification::centredLeft);
    g.setColour(PF_YELLOW); g.fillRoundedRectangle(16, 362, 868, 240, 14);
    g.setColour(PF_INK); g.setFont(Font(FontOptions(13.f, Font::bold)));
    for (int i = 0; i < COUNT; ++i) g.drawText(PF[i].label, 22 + (i % 8) * 107, 368 + (i / 8) * 78, 107, 16, Justification::centred);
  }
  void resized() override {
    playButton.setBounds(16, 176, 100, 32); stopButton.setBounds(124, 176, 80, 32); loop.setBounds(212, 176, 80, 32);
    dice.setBounds(300, 176, 110, 32); save.setBounds(418, 176, 130, 32); wav.setBounds(556, 176, 130, 32); groups.setBounds(694, 176, 190, 32);
    for (int i = 0; i < pads.size(); ++i) pads[i]->setBounds(16 + (i % 6) * 145, 220 + (i / 6) * 68, 138, 60);
    for (int i = 0; i < (int) controls.size(); ++i) {
      const int x = 22 + (i % 8) * 107, y = 384 + (i / 8) * 78;
      if (dynamic_cast<ComboBox*>(controls[(size_t) i])) controls[(size_t) i]->setBounds(x + 8, y + 16, 91, 26);
      else controls[(size_t) i]->setBounds(x + 23, y, 60, 60);
    }
    keyboard.setBounds(16, 614, 868, 72);
  }
};
AudioProcessorEditor* PFProcessor::createEditor() { return new PFEditor(*this); }
AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new PFProcessor(); }
