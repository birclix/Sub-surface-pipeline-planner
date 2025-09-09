#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <memory>
#include <sstream>
#include <iomanip>

using namespace std;
using namespace sf;

// Enumeration for different utility types
enum class UtilityType { TELECOM = 1, WATER = 2, GAS = 3 };

// Convert utility type enum to string representation
string utilityTypeToStr(UtilityType t) {
    switch (t) {
    case UtilityType::TELECOM: return "Telecom";
    case UtilityType::WATER: return "Water";
    case UtilityType::GAS: return "Gas";
    default: return "Unknown";
    }
}

// Simple 2D point structure
struct Point {
    double x, y;
    Point() : x(0), y(0) {}
    Point(double x, double y) : x(x), y(y) {}

    // Calculate distance to another point
    double distanceTo(const Point& other) const {
        return hypot(x - other.x, y - other.y);
    }
};

// Represents a patch of soil with location and hardness
struct SoilPatch {
    Point location;
    string hardness;
};

// Manages soil patches and provides soil information
class SoilMap {
    vector<SoilPatch> patches;
    const double radius = 5.0; // Detection radius for soil patches

public:
    // Add a new soil patch to the map
    void addPatch(const Point& loc, const string& hardness) {
        patches.push_back({ loc, hardness });
    }

    // Get soil hardness at a specific point
    string getSoilHardnessAt(const Point& p) const {
        for (const auto& patch : patches) {
            if (p.distanceTo(patch.location) <= radius) {
                return patch.hardness;
            }
        }
        return "unknown";
    }

    // Check if there's hard soil between two points
    bool isHardSoilOnPath(const Point& start, const Point& end) {
        const int steps = 20; // Number of steps to check along the path
        for (int i = 0; i <= steps; ++i) {
            double t = static_cast<double>(i) / steps;
            // Interpolate point along the path
            Point p = { start.x + t * (end.x - start.x), start.y + t * (end.y - start.y) };
            for (const auto& patch : patches) {
                if (p.distanceTo(patch.location) <= radius && patch.hardness == "hard")
                    return true;
            }
        }
        return false;
    }

    // Get all soil patches
    const vector<SoilPatch>& getPatches() const { return patches; }

    // Get color representation for soil hardness
    Color getSoilColor(const string& hardness) const {
        if (hardness == "soft") return Color::Green;
        else if (hardness == "mild") return Color::Yellow;
        else if (hardness == "hard") return Color::Red;
        return Color::White;
    }
};

// Base class for all pipeline types
class PipelineBase {
protected:
    Point start, end;
    UtilityType type;

public:
    PipelineBase(Point s, Point e, UtilityType t) : start(s), end(e), type(t) {}
    virtual ~PipelineBase() {}

    // Pure virtual function for cost calculation
    virtual double getEstimatedCost(const SoilMap& soilMap) const = 0;

    // Getters
    UtilityType getType() const { return type; }
    Point getStart() const { return start; }
    Point getEnd() const { return end; }

    // Get color representation for pipeline type
    Color getPipelineColor() const {
        switch (type) {
        case UtilityType::TELECOM: return Color::Cyan;
        case UtilityType::WATER: return Color::Blue;
        case UtilityType::GAS: return Color::Magenta;
        default: return Color::White;
        }
    }

    // Check if this pipeline overlaps with another
    bool isOverlappingWith(const PipelineBase& other) const {
        const int steps = 20; // Number of steps to check for overlap
        for (int i = 0; i <= steps; ++i) {
            double t1 = static_cast<double>(i) / steps;
            Point p1 = { start.x + t1 * (end.x - start.x), start.y + t1 * (end.y - start.y) };

            for (int j = 0; j <= steps; ++j) {
                double t2 = static_cast<double>(j) / steps;
                Point p2 = { other.start.x + t2 * (other.end.x - other.start.x),
                            other.start.y + t2 * (other.end.y - other.start.y) };

                if (p1.distanceTo(p2) < 2.0) // Threshold distance for overlap
                    return true;
            }
        }
        return false;
    }
};

// Telecom pipeline implementation
class TelecomPipeline : public PipelineBase {
public:
    TelecomPipeline(Point s, Point e) : PipelineBase(s, e, UtilityType::TELECOM) {}

    // Calculate cost based on soil conditions
    double getEstimatedCost(const SoilMap& soilMap) const override {
        const int steps = 20;
        double cost = 0;
        for (int i = 0; i <= steps; ++i) {
            double t = static_cast<double>(i) / steps;
            Point p = { start.x + t * (end.x - start.x), start.y + t * (end.y - start.y) };
            string h = soilMap.getSoilHardnessAt(p);
            if (h == "soft") cost += 5;
            else if (h == "mild") cost += 15;
            else if (h == "hard") cost += 30;
            else cost += 10; // Default cost for unknown soil
        }
        return cost;
    }
};

// Water pipeline implementation
class WaterPipeline : public PipelineBase {
public:
    WaterPipeline(Point s, Point e) : PipelineBase(s, e, UtilityType::WATER) {}

    // Calculate cost based on soil conditions
    double getEstimatedCost(const SoilMap& soilMap) const override {
        const int steps = 20;
        double cost = 0;
        for (int i = 0; i <= steps; ++i) {
            double t = static_cast<double>(i) / steps;
            Point p = { start.x + t * (end.x - start.x), start.y + t * (end.y - start.y) };
            string h = soilMap.getSoilHardnessAt(p);
            if (h == "soft") cost += 10;
            else if (h == "mild") cost += 20;
            else if (h == "hard") cost += 40;
            else cost += 15; // Default cost for unknown soil
        }
        return cost;
    }
};

// Gas pipeline implementation
class GasPipeline : public PipelineBase {
public:
    GasPipeline(Point s, Point e) : PipelineBase(s, e, UtilityType::GAS) {}

    // Calculate cost based on soil conditions
    double getEstimatedCost(const SoilMap& soilMap) const override {
        const int steps = 20;
        double cost = 0;
        for (int i = 0; i <= steps; ++i) {
            double t = static_cast<double>(i) / steps;
            Point p = { start.x + t * (end.x - start.x), start.y + t * (end.y - start.y) };
            string h = soilMap.getSoilHardnessAt(p);
            if (h == "soft") cost += 20;
            else if (h == "mild") cost += 30;
            else if (h == "hard") cost += 60;
            else cost += 25; // Default cost for unknown soil
        }
        return cost;
    }
};

// GUI button class
class Button {
private:
    RectangleShape shape;
    Text text;
    bool isPressed;
    Color normalColor, hoverColor, pressedColor;

public:
    Button(Vector2f position, Vector2f size, const string& buttonText, Font& font, unsigned int charSize = 16) {
        shape.setPosition(position);
        shape.setSize(size);
        normalColor = Color(70, 130, 180);   // Steel blue
        hoverColor = Color(100, 149, 237);   // Cornflower blue
        pressedColor = Color(25, 25, 112);   // Midnight blue
        shape.setFillColor(normalColor);

        text.setFont(font);
        text.setString(buttonText);
        text.setCharacterSize(charSize);
        text.setFillColor(Color::White);

        // Center text in button
        FloatRect textBounds = text.getLocalBounds();
        text.setPosition(
            position.x + (size.x - textBounds.width) / 2,
            position.y + (size.y - textBounds.height) / 2
        );

        isPressed = false;
    }

    // Update button state based on mouse position
    void update(Vector2i mousePos, bool mousePressed) {
        bool wasPressed = isPressed;
        isPressed = shape.getGlobalBounds().contains(static_cast<Vector2f>(mousePos));

        if (isPressed && mousePressed) {
            shape.setFillColor(pressedColor);
        }
        else if (isPressed) {
            shape.setFillColor(hoverColor);
        }
        else {
            shape.setFillColor(normalColor);
        }
    }

    // Check if button was clicked
    bool isClicked(Vector2i mousePos, bool mouseClicked) {
        return shape.getGlobalBounds().contains(static_cast<Vector2f>(mousePos)) && mouseClicked;
    }

    // Draw button to the window
    void draw(RenderWindow& window) {
        window.draw(shape);
        window.draw(text);
    }
};

// Text input field class
class InputField {
private:
    RectangleShape shape;
    Text text;
    Text label;
    string inputString;
    bool active;
    Clock blinkClock;
    bool showCursor;

public:
    InputField(Vector2f position, Vector2f size, const string& labelText, Font& font) {
        shape.setPosition(position);
        shape.setSize(size);
        shape.setFillColor(Color::White);
        shape.setOutlineThickness(2);
        shape.setOutlineColor(Color::Black);

        text.setFont(font);
        text.setCharacterSize(16);
        text.setFillColor(Color::Black);
        text.setPosition(position.x + 5, position.y + 5);

        label.setFont(font);
        label.setString(labelText);
        label.setCharacterSize(14);
        label.setFillColor(Color::White);
        label.setPosition(position.x, position.y - 20);

        active = false;
        showCursor = false;
    }

    // Update field state based on mouse and input
    void update(Vector2i mousePos, bool mouseClicked) {
        bool wasActive = active;
        active = shape.getGlobalBounds().contains(static_cast<Vector2f>(mousePos)) && mouseClicked;

        if (active != wasActive) {
            shape.setOutlineColor(active ? Color::Blue : Color::Black);
        }

        // Blink cursor when active
        if (blinkClock.getElapsedTime().asMilliseconds() > 500) {
            showCursor = !showCursor;
            blinkClock.restart();
        }

        string displayText = inputString;
        if (active && showCursor) {
            displayText += "|";
        }
        text.setString(displayText);
    }

    // Handle text input events
    void handleTextInput(Uint32 unicode) {
        if (!active) return;

        if (unicode == 8 && !inputString.empty()) { // Backspace
            inputString.pop_back();
        }
        else if (unicode >= 32 && unicode < 127) { // Printable characters
            inputString += static_cast<char>(unicode);
        }
    }

    // Draw input field to the window
    void draw(RenderWindow& window) {
        window.draw(label);
        window.draw(shape);
        window.draw(text);
    }

    // Getters and setters
    string getValue() const { return inputString; }
    void setValue(const string& value) { inputString = value; }
    bool isActive() const { return active; }
};

// Main application class
class SubsurfaceGUI {
private:
    RenderWindow window;
    Font font;
    SoilMap soilMap;
    vector<shared_ptr<PipelineBase>> pipelines;

    vector<Button> buttons;
    vector<InputField> inputFields;
    Text titleText, infoText, statusText;

    // Application modes
    enum class Mode { MENU, ADD_PIPELINE, VIEW_PIPELINES, SOIL_INFO };
    Mode currentMode;
    UtilityType selectedUtilityType;
    UtilityType pipelineFilter;
    Point startPoint, endPoint;
    bool settingStartPoint, settingEndPoint;
    string statusMessage;

    // Map display parameters
    float mapOffsetX, mapOffsetY;
    float mapScale;

public:
    // Constructor - initialize window and UI
    SubsurfaceGUI() : window(VideoMode(1400, 900), "Subsurface Network Layout Planner"),
        currentMode(Mode::MENU), selectedUtilityType(UtilityType::TELECOM),
        pipelineFilter(UtilityType::TELECOM),
        settingStartPoint(false), settingEndPoint(false),
        mapOffsetX(350), mapOffsetY(120), mapScale(4.0f) {

        if (!font.loadFromFile("ariblk.ttf")) {
            cout << "Warning: Could not load font. Using default font." << endl;
        }

        initializeSoilMap();
        initializeUI();
        statusMessage = "Welcome to Subsurface Pipeline Planner";
    }

    // Initialize soil map with test data
    void initializeSoilMap() {
        for (int x = 0; x <= 110; x += 5) {
            for (int y = 0; y <= 160; y += 5) {
                // Create bands of soil hardness based on y coordinate
                string h = (y <= 50) ? "soft" : (y <= 100) ? "mild" : "hard";
                soilMap.addPatch(Point(x, y), h);
            }
        }
    }

    // Set up initial UI elements
    void initializeUI() {
        titleText.setFont(font);
        titleText.setString("Subsurface Network Layout Planner");
        titleText.setCharacterSize(22);
        titleText.setFillColor(Color::White);
        FloatRect titleBounds = titleText.getLocalBounds();
        titleText.setOrigin(titleBounds.width / 2, 0);
        titleText.setPosition(window.getSize().x / 2, 10);

        infoText.setFont(font);
        infoText.setCharacterSize(14);
        infoText.setFillColor(Color::White);
        infoText.setPosition(10, 400);

        statusText.setFont(font);
        statusText.setCharacterSize(16);
        statusText.setFillColor(Color::Yellow);
        FloatRect statusBounds = statusText.getLocalBounds();
        statusText.setOrigin(statusBounds.width / 2, 0);
        statusText.setPosition(window.getSize().x / 2, window.getSize().y - 40);

        setupMenuButtons();
    }

    // Set up main menu buttons
    void setupMenuButtons() {
        buttons.clear();
        inputFields.clear();
        buttons.emplace_back(Vector2f(10, 50), Vector2f(180, 45), "Add Pipeline", font, 14);
        buttons.emplace_back(Vector2f(10, 105), Vector2f(180, 45), "View Pipelines", font, 14);
        buttons.emplace_back(Vector2f(10, 160), Vector2f(180, 45), "Soil Info", font, 14);
        buttons.emplace_back(Vector2f(10, 215), Vector2f(180, 45), "Exit", font, 14);
    }

    // Set up UI for adding pipelines
    void setupAddPipelineUI() {
        buttons.clear();
        buttons.emplace_back(Vector2f(10, 50), Vector2f(80, 35), "Telecom", font, 14);
        buttons.emplace_back(Vector2f(100, 50), Vector2f(80, 35), "Water", font, 14);
        buttons.emplace_back(Vector2f(190, 50), Vector2f(80, 35), "Gas", font, 14);

        buttons.emplace_back(Vector2f(10, 95), Vector2f(130, 35), "Set Start Point", font, 14);
        buttons.emplace_back(Vector2f(150, 95), Vector2f(130, 35), "Set End Point", font, 14);

        buttons.emplace_back(Vector2f(10, 140), Vector2f(120, 35), "Create Pipeline", font, 14);
        buttons.emplace_back(Vector2f(140, 140), Vector2f(80, 35), "Back", font, 14);

        inputFields.clear();
        inputFields.emplace_back(Vector2f(10, 200), Vector2f(80, 30), "Start X:", font);
        inputFields.emplace_back(Vector2f(100, 200), Vector2f(80, 30), "Start Y:", font);
        inputFields.emplace_back(Vector2f(10, 250), Vector2f(80, 30), "End X:", font);
        inputFields.emplace_back(Vector2f(100, 250), Vector2f(80, 30), "End Y:", font);
    }

    // Set up UI for viewing pipelines
    void setupViewPipelinesUI() {
        buttons.clear();
        inputFields.clear();
        buttons.emplace_back(Vector2f(10, 50), Vector2f(80, 35), "Telecom", font, 14);
        buttons.emplace_back(Vector2f(100, 50), Vector2f(80, 35), "Water", font, 14);
        buttons.emplace_back(Vector2f(190, 50), Vector2f(80, 35), "Gas", font, 14);
        buttons.emplace_back(Vector2f(10, 95), Vector2f(80, 35), "All", font, 14);
        buttons.emplace_back(Vector2f(100, 95), Vector2f(80, 35), "Back", font, 14);
    }

    // Main application loop
    void run() {
        while (window.isOpen()) {
            handleEvents();
            update();
            render();
        }
    }

    // Handle SFML events
    void handleEvents() {
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed) {
                window.close();
            }

            // Handle text input for active input fields
            if (event.type == Event::TextEntered) {
                for (auto& field : inputFields) {
                    field.handleTextInput(event.text.unicode);
                }
            }

            // Handle mouse clicks
            if (event.type == Event::MouseButtonPressed) {
                if (event.mouseButton.button == Mouse::Left) {
                    handleMouseClick(Vector2i(event.mouseButton.x, event.mouseButton.y));
                }
            }
        }
    }

    // Route mouse clicks to appropriate handler based on current mode
    void handleMouseClick(Vector2i mousePos) {
        switch (currentMode) {
        case Mode::MENU:
            handleMenuClick(mousePos);
            break;
        case Mode::ADD_PIPELINE:
            handleAddPipelineClick(mousePos);
            break;
        case Mode::VIEW_PIPELINES:
            handleViewPipelinesClick(mousePos);
            break;
        case Mode::SOIL_INFO:
            if (buttons[0].isClicked(mousePos, true)) {
                currentMode = Mode::MENU;
                setupMenuButtons();
                statusMessage = "Welcome to Subsurface Pipeline Planner";
            }
            break;
        }
    }

    // Handle clicks in main menu mode
    void handleMenuClick(Vector2i mousePos) {
        if (buttons[0].isClicked(mousePos, true)) {
            currentMode = Mode::ADD_PIPELINE;
            setupAddPipelineUI();
            statusMessage = "Select pipeline type and set coordinates";
        }
        else if (buttons[1].isClicked(mousePos, true)) {
            currentMode = Mode::VIEW_PIPELINES;
            pipelineFilter = static_cast<UtilityType>(0); // Show all
            setupViewPipelinesUI();
            statusMessage = "View existing pipelines";
        }
        else if (buttons[2].isClicked(mousePos, true)) {
            currentMode = Mode::SOIL_INFO;
            buttons.clear();
            inputFields.clear();
            buttons.emplace_back(Vector2f(10, 50), Vector2f(100, 35), "Back", font);
            statusMessage = "Soil hardness map - Green: Soft, Yellow: Mild, Red: Hard";
        }
        else if (buttons[3].isClicked(mousePos, true)) {
            window.close();
        }
    }

    // Handle clicks in add pipeline mode
    void handleAddPipelineClick(Vector2i mousePos) {
        if (buttons[0].isClicked(mousePos, true)) {
            selectedUtilityType = UtilityType::TELECOM;
            statusMessage = "Telecom pipeline selected";
        }
        else if (buttons[1].isClicked(mousePos, true)) {
            selectedUtilityType = UtilityType::WATER;
            statusMessage = "Water pipeline selected";
        }
        else if (buttons[2].isClicked(mousePos, true)) {
            selectedUtilityType = UtilityType::GAS;
            statusMessage = "Gas pipeline selected";
        }
        else if (buttons[3].isClicked(mousePos, true)) {
            settingStartPoint = true;
            settingEndPoint = false;
            statusMessage = "Click on the map to set start point";
        }
        else if (buttons[4].isClicked(mousePos, true)) {
            settingEndPoint = true;
            settingStartPoint = false;
            statusMessage = "Click on the map to set end point";
        }
        else if (buttons[5].isClicked(mousePos, true)) {
            createPipeline();
        }
        else if (buttons[6].isClicked(mousePos, true)) {
            currentMode = Mode::MENU;
            setupMenuButtons();
            settingStartPoint = false;
            settingEndPoint = false;
            startPoint = Point(0, 0);
            endPoint = Point(0, 0);
            statusMessage = "Welcome to Subsurface Pipeline Planner";
        }
        else if (settingStartPoint || settingEndPoint) {
            // Handle setting points on the map
            Point mapPoint = screenToMapCoordinates(mousePos);
            if (mapPoint.x >= 0 && mapPoint.x <= 110 && mapPoint.y >= 0 && mapPoint.y <= 160) {
                if (settingStartPoint) {
                    startPoint = mapPoint;
                    inputFields[0].setValue(to_string((int)startPoint.x));
                    inputFields[1].setValue(to_string((int)startPoint.y));
                    settingStartPoint = false;
                    statusMessage = "Start point set to (" + to_string((int)startPoint.x) + ", " + to_string((int)startPoint.y) + ")";
                }
                else if (settingEndPoint) {
                    endPoint = mapPoint;
                    inputFields[2].setValue(to_string((int)endPoint.x));
                    inputFields[3].setValue(to_string((int)endPoint.y));
                    settingEndPoint = false;
                    statusMessage = "End point set to (" + to_string((int)endPoint.x) + ", " + to_string((int)endPoint.y) + ")";
                }
            }
        }
    }

    // Handle clicks in view pipelines mode
    void handleViewPipelinesClick(Vector2i mousePos) {
        if (buttons[4].isClicked(mousePos, true)) {
            currentMode = Mode::MENU;
            setupMenuButtons();
            statusMessage = "Welcome to Subsurface Pipeline Planner";
        }
        else if (buttons[0].isClicked(mousePos, true)) {
            pipelineFilter = UtilityType::TELECOM;
            statusMessage = "Showing only Telecom pipelines";
        }
        else if (buttons[1].isClicked(mousePos, true)) {
            pipelineFilter = UtilityType::WATER;
            statusMessage = "Showing only Water pipelines";
        }
        else if (buttons[2].isClicked(mousePos, true)) {
            pipelineFilter = UtilityType::GAS;
            statusMessage = "Showing only Gas pipelines";
        }
        else if (buttons[3].isClicked(mousePos, true)) {
            pipelineFilter = static_cast<UtilityType>(0);
            statusMessage = "Showing all pipelines";
        }
    }

    // Convert screen coordinates to map coordinates
    Point screenToMapCoordinates(Vector2i screenPos) {
        return Point(
            (screenPos.x - mapOffsetX) / mapScale,
            (screenPos.y - mapOffsetY) / mapScale
        );
    }

    // Convert map coordinates to screen coordinates
    Vector2f mapToScreenCoordinates(const Point& mapPoint) {
        return Vector2f(
            mapPoint.x * mapScale + mapOffsetX,
            mapPoint.y * mapScale + mapOffsetY
        );
    }

    // Create a new pipeline based on current settings
    void createPipeline() {
        try {
            // Try to get coordinates from input fields
            if (!inputFields[0].getValue().empty()) startPoint.x = stod(inputFields[0].getValue());
            if (!inputFields[1].getValue().empty()) startPoint.y = stod(inputFields[1].getValue());
            if (!inputFields[2].getValue().empty()) endPoint.x = stod(inputFields[2].getValue());
            if (!inputFields[3].getValue().empty()) endPoint.y = stod(inputFields[3].getValue());
        }
        catch (const exception&) {
            statusMessage = "Invalid coordinates entered";
            return;
        }

        // Check for hard soil on path
        if (soilMap.isHardSoilOnPath(startPoint, endPoint)) {
            statusMessage = "ERROR: Cannot place pipeline due to hard soil on path";
            return;
        }

        // Create appropriate pipeline type
        shared_ptr<PipelineBase> pipeline;
        if (selectedUtilityType == UtilityType::TELECOM) {
            pipeline = make_shared<TelecomPipeline>(startPoint, endPoint);
        }
        else if (selectedUtilityType == UtilityType::WATER) {
            pipeline = make_shared<WaterPipeline>(startPoint, endPoint);
        }
        else if (selectedUtilityType == UtilityType::GAS) {
            pipeline = make_shared<GasPipeline>(startPoint, endPoint);
        }

        // Check for overlaps with existing pipelines
        for (const auto& existing : pipelines) {
            if (pipeline->isOverlappingWith(*existing)) {
                statusMessage = "ERROR: Pipeline overlaps with existing pipeline";
                return;
            }
        }

        // Add pipeline and show cost
        double cost = pipeline->getEstimatedCost(soilMap);
        pipelines.push_back(pipeline);

        ostringstream oss;
        oss << fixed << setprecision(2);
        oss << utilityTypeToStr(selectedUtilityType) << " pipeline added successfully! Cost: $" << cost;
        statusMessage = oss.str();
    }

    // Update UI elements
    void update() {
        Vector2i mousePos = Mouse::getPosition(window);
        bool mousePressed = Mouse::isButtonPressed(Mouse::Left);

        // Update button states
        for (auto& button : buttons) {
            button.update(mousePos, mousePressed);
        }

        // Update input field states
        for (auto& field : inputFields) {
            field.update(mousePos, mousePressed);
        }

        // Update status text position
        statusText.setString(statusMessage);
        FloatRect statusBounds = statusText.getLocalBounds();
        statusText.setOrigin(statusBounds.width / 2, 0);
        statusText.setPosition(window.getSize().x / 2, window.getSize().y - 40);

        updateInfoText();
    }

    // Update information text based on current mode
    void updateInfoText() {
        string info;
        switch (currentMode) {
        case Mode::MENU:
            info = "Instructions:\nAdd Pipeline: Create new utility lines\n"
                "View Pipelines: See existing installations\n"
                "Soil Info: View ground conditions\n\n"
                "Select an option above to continue.";
            break;
        case Mode::ADD_PIPELINE:
            info = "Pipeline Creation:\n\n";
            info += "Type: " + utilityTypeToStr(selectedUtilityType) + "\n";
            info += "Start: (" + to_string((int)startPoint.x) + ", " + to_string((int)startPoint.y) + ")\n";
            info += "End: (" + to_string((int)endPoint.x) + ", " + to_string((int)endPoint.y) + ")\n\n";
            info += "1. Select pipeline type\n"
                "2. Set coordinates (buttons or fields)\n"
                "3. Click 'Create Pipeline'";
            break;
        case Mode::VIEW_PIPELINES: {
            info = "Pipeline Viewer:\n\n";
            int telecomCount = 0, waterCount = 0, gasCount = 0;
            for (const auto& pipeline : pipelines) {
                switch (pipeline->getType()) {
                case UtilityType::TELECOM: telecomCount++; break;
                case UtilityType::WATER: waterCount++; break;
                case UtilityType::GAS: gasCount++; break;
                }
            }

            info += "Total: " + to_string(pipelines.size()) + " pipelines\n";
            info += "• Telecom: " + to_string(telecomCount) + "\n";
            info += "• Water: " + to_string(waterCount) + "\n";
            info += "• Gas: " + to_string(gasCount) + "\n\n";

            info += "Legend:\n• Cyan = Telecom\n• Blue = Water\n• Magenta = Gas\n\n";

            if (pipelineFilter == static_cast<UtilityType>(0)) {
                info += "Showing: ALL pipelines";
            }
            else {
                info += "Showing: " + utilityTypeToStr(pipelineFilter) + " only";
            }
            break;
        }
        case Mode::SOIL_INFO:
            info = "Soil Conditions:\n\n";
            info += "• Green = Soft (0-50m)\n"
                "• Yellow = Mild (50-100m)\n"
                "• Red = Hard (100-160m)\n\n"
                "Pipelines cannot pass through\n"
                "hard soil areas (red zones).";
            break;
        }
        infoText.setString(info);
    }

    // Render the application
    void render() {
        window.clear(Color(40, 40, 40));

        // Draw map and pipelines when not in main menu
        if (currentMode != Mode::MENU) {
            drawSoilMap();
            if (currentMode == Mode::ADD_PIPELINE || currentMode == Mode::VIEW_PIPELINES) {
                drawPipelines();
            }
        }

        // Draw UI panel
        RectangleShape uiPanel;
        uiPanel.setPosition(0, 0);
        uiPanel.setSize(Vector2f(320, window.getSize().y));
        uiPanel.setFillColor(Color(60, 60, 60, 220));
        uiPanel.setOutlineThickness(2);
        uiPanel.setOutlineColor(Color(100, 100, 100));
        window.draw(uiPanel);

        window.draw(titleText);

        // Draw buttons and input fields
        for (auto& button : buttons) {
            button.draw(window);
        }

        for (auto& field : inputFields) {
            field.draw(window);
        }

        window.draw(infoText);
        window.draw(statusText);

        window.display();
    }

    // Draw the soil map
    void drawSoilMap() {
        // Draw map background
        RectangleShape mapBackground;
        mapBackground.setPosition(mapOffsetX - 10, mapOffsetY - 10);
        mapBackground.setSize(Vector2f(110 * mapScale + 20, 160 * mapScale + 20));
        mapBackground.setFillColor(Color(20, 20, 20));
        mapBackground.setOutlineThickness(2);
        mapBackground.setOutlineColor(Color::White);
        window.draw(mapBackground);

        // Draw soil patches
        for (const auto& patch : soilMap.getPatches()) {
            Vector2f screenPos = mapToScreenCoordinates(patch.location);
            CircleShape circle(3.0f);
            circle.setPosition(screenPos.x - 3.0f, screenPos.y - 3.0f);
            circle.setFillColor(soilMap.getSoilColor(patch.hardness));
            window.draw(circle);
        }

        // Draw grid lines
        for (int x = 0; x <= 110; x += 20) {
            Vector2f start = mapToScreenCoordinates(Point(static_cast<double>(x), 0.0));
            Vector2f end = mapToScreenCoordinates(Point(static_cast<double>(x), 160.0));
            Vertex line[] = {
                Vertex(start, Color(100, 100, 100, 100)),
                Vertex(end, Color(100, 100, 100, 100))
            };
            window.draw(line, 2, Lines);
        }

        for (int y = 0; y <= 160; y += 20) {
            Vector2f start = mapToScreenCoordinates(Point(0.0, static_cast<double>(y)));
            Vector2f end = mapToScreenCoordinates(Point(110.0, static_cast<double>(y)));
            Vertex line[] = {
                Vertex(start, Color(100, 100, 100, 100)),
                Vertex(end, Color(100, 100, 100, 100))
            };
            window.draw(line, 2, Lines);
        }
    }

    // Draw pipelines
    void drawPipelines() {
        for (const auto& pipeline : pipelines) {
            bool shouldDraw = false;
            if (currentMode == Mode::ADD_PIPELINE) {
                shouldDraw = true;
            }
            else if (currentMode == Mode::VIEW_PIPELINES) {
                if (pipelineFilter == static_cast<UtilityType>(0)) {
                    shouldDraw = true;
                }
                else {
                    shouldDraw = (pipeline->getType() == pipelineFilter);
                }
            }

            if (!shouldDraw) continue;

            // Convert coordinates to screen space
            Vector2f startScreen = mapToScreenCoordinates(pipeline->getStart());
            Vector2f endScreen = mapToScreenCoordinates(pipeline->getEnd());

            // Create line shape
            RectangleShape pipelineLine;
            Vector2f direction = endScreen - startScreen;
            float length = sqrt(direction.x * direction.x + direction.y * direction.y);
            float angle = atan2(direction.y, direction.x) * 180.0f / 3.14159f;

            pipelineLine.setSize(Vector2f(length, 4.0f));
            pipelineLine.setPosition(startScreen);
            pipelineLine.setOrigin(0.0f, 2.0f);
            pipelineLine.setRotation(angle);
            pipelineLine.setFillColor(pipeline->getPipelineColor());
            window.draw(pipelineLine);

            // Draw start and end points
            CircleShape startPoint(6.0f);
            startPoint.setPosition(startScreen.x - 6.0f, startScreen.y - 6.0f);
            startPoint.setFillColor(pipeline->getPipelineColor());
            startPoint.setOutlineThickness(2.0f);
            startPoint.setOutlineColor(Color::White);
            window.draw(startPoint);

            CircleShape endPoint(6.0f);
            endPoint.setPosition(endScreen.x - 6.0f, endScreen.y - 6.0f);
            endPoint.setFillColor(pipeline->getPipelineColor());
            endPoint.setOutlineThickness(2.0f);
            endPoint.setOutlineColor(Color::White);
            window.draw(endPoint);
        }
    }
};

// Main function
int main() {
    SubsurfaceGUI app;
    app.run();
    return 0;
}