// ============================================================
// EFC152 - 4-WAY TRAFFIC LIGHT CONTROLLER
// WITH PEDESTRIAN CROSSING
// ============================================================

// -------------------- NORTH --------------------
const byte NORTH_RED = 2;
const byte NORTH_YELLOW = 3;
const byte NORTH_GREEN = 4;

// -------------------- SOUTH --------------------
const byte SOUTH_RED = 5;
const byte SOUTH_YELLOW = 6;
const byte SOUTH_GREEN = 7;

// --------------------- EAST --------------------
const byte EAST_RED = 8;
const byte EAST_YELLOW = 9;
const byte EAST_GREEN = 10;

// --------------------- WEST --------------------
const byte WEST_RED = 11;
const byte WEST_YELLOW = 12;
const byte WEST_GREEN = 13;

// ------------------ PEDESTRIAN -----------------
const byte PED_BUTTON = A0;
const byte WALK_LED = A1;
const byte DONT_WALK_LED = A2;


// ============================================================
// TIMING VALUES
// ============================================================

const unsigned long GREEN_TIME = 7000;       // 7 seconds
const unsigned long YELLOW_TIME = 2000;      // 2 seconds
const unsigned long ALL_RED_TIME = 2000;     // 2 seconds
const unsigned long WALK_TIME = 5000;        // 5 seconds
const unsigned long DONT_WALK_TIME = 2000;   // 2 seconds
const unsigned long DEBOUNCE_TIME = 50;      // 50 ms


// ============================================================
// TRAFFIC STATES
// ============================================================

const byte STATE_NS_GREEN = 0;
const byte STATE_NS_YELLOW = 1;
const byte STATE_ALL_RED_TO_EW = 2;
const byte STATE_PED_WALK_TO_EW = 3;
const byte STATE_PED_DONT_WALK_TO_EW = 4;

const byte STATE_EW_GREEN = 5;
const byte STATE_EW_YELLOW = 6;
const byte STATE_ALL_RED_TO_NS = 7;
const byte STATE_PED_WALK_TO_NS = 8;
const byte STATE_PED_DONT_WALK_TO_NS = 9;


// Current state
byte currentState = STATE_NS_GREEN;

unsigned long stateStartTime = 0;


// ============================================================
// PEDESTRIAN REQUEST VARIABLES
// ============================================================

// Stores the request until it can safely be served.
bool pedestrianRequest = false;

// Button debounce variables.
bool lastRawButtonState = HIGH;
bool stableButtonState = HIGH;

unsigned long lastDebounceTime = 0;


// ============================================================
// TRAFFIC LIGHT FUNCTIONS
// ============================================================

void allTrafficOff()
{
  digitalWrite(NORTH_RED, LOW);
  digitalWrite(NORTH_YELLOW, LOW);
  digitalWrite(NORTH_GREEN, LOW);

  digitalWrite(SOUTH_RED, LOW);
  digitalWrite(SOUTH_YELLOW, LOW);
  digitalWrite(SOUTH_GREEN, LOW);

  digitalWrite(EAST_RED, LOW);
  digitalWrite(EAST_YELLOW, LOW);
  digitalWrite(EAST_GREEN, LOW);

  digitalWrite(WEST_RED, LOW);
  digitalWrite(WEST_YELLOW, LOW);
}


void allRed()
{
  allTrafficOff();

  digitalWrite(NORTH_RED, HIGH);
  digitalWrite(SOUTH_RED, HIGH);
  digitalWrite(EAST_RED, HIGH);
  digitalWrite(WEST_RED, HIGH);
}


void northSouthGreen()
{
  allTrafficOff();

  digitalWrite(NORTH_GREEN, HIGH);
  digitalWrite(SOUTH_GREEN, HIGH);

  digitalWrite(EAST_RED, HIGH);
  digitalWrite(WEST_RED, HIGH);
}


void northSouthYellow()
{
  allTrafficOff();

  digitalWrite(NORTH_YELLOW, HIGH);
  digitalWrite(SOUTH_YELLOW, HIGH);

  digitalWrite(EAST_RED, HIGH);
  digitalWrite(WEST_RED, HIGH);
}


void eastWestGreen()
{
  allTrafficOff();

  digitalWrite(NORTH_RED, HIGH);
  digitalWrite(SOUTH_RED, HIGH);

  digitalWrite(EAST_GREEN, HIGH);
  digitalWrite(WEST_GREEN, HIGH);
}


void eastWestYellow()
{
  allTrafficOff();

  digitalWrite(NORTH_RED, HIGH);
  digitalWrite(SOUTH_RED, HIGH);

  digitalWrite(EAST_YELLOW, HIGH);
  digitalWrite(WEST_YELLOW, HIGH);
}


void pedestrianWalk()
{
  // All traffic stops during WALK.
  allRed();

  digitalWrite(WALK_LED, HIGH);
  digitalWrite(DONT_WALK_LED, LOW);
}


void pedestrianDontWalk()
{
  // Traffic remains stopped during DON'T WALK.
  allRed();

  digitalWrite(WALK_LED, LOW);
  digitalWrite(DONT_WALK_LED, HIGH);
}


// ============================================================
// CHANGE STATE
// ============================================================

void setState(byte newState)
{
  currentState = newState;
  stateStartTime = millis();

  switch (currentState)
  {
    case STATE_NS_GREEN:
      northSouthGreen();
      digitalWrite(WALK_LED, LOW);
      digitalWrite(DONT_WALK_LED, HIGH);
      break;

    case STATE_NS_YELLOW:
      northSouthYellow();
      digitalWrite(WALK_LED, LOW);
      digitalWrite(DONT_WALK_LED, HIGH);
      break;

    case STATE_ALL_RED_TO_EW:
      allRed();
      digitalWrite(WALK_LED, LOW);
      digitalWrite(DONT_WALK_LED, HIGH);
      break;

    case STATE_PED_WALK_TO_EW:
      pedestrianRequest = false;
      pedestrianWalk();
      break;

    case STATE_PED_DONT_WALK_TO_EW:
      pedestrianDontWalk();
      break;

    case STATE_EW_GREEN:
      eastWestGreen();
      digitalWrite(WALK_LED, LOW);
      digitalWrite(DONT_WALK_LED, HIGH);
      break;

    case STATE_EW_YELLOW:
      eastWestYellow();
      digitalWrite(WALK_LED, LOW);
      digitalWrite(DONT_WALK_LED, HIGH);
      break;

    case STATE_ALL_RED_TO_NS:
      allRed();
      digitalWrite(WALK_LED, LOW);
      digitalWrite(DONT_WALK_LED, HIGH);
      break;

    case STATE_PED_WALK_TO_NS:
      pedestrianRequest = false;
      pedestrianWalk();
      break;

    case STATE_PED_DONT_WALK_TO_NS:
      pedestrianDontWalk();
      break;
  }
}


// ============================================================
// PEDESTRIAN BUTTON DEBOUNCE
// ============================================================

void checkPedestrianButton()
{
  bool rawButtonState = digitalRead(PED_BUTTON);

  // Detect raw button change.
  if (rawButtonState != lastRawButtonState)
  {
    lastDebounceTime = millis();
  }

  // Accept the new state after 50 ms of stability.
  if ((millis() - lastDebounceTime) >= DEBOUNCE_TIME)
  {
    if (rawButtonState != stableButtonState)
    {
      stableButtonState = rawButtonState;

      // INPUT_PULLUP means LOW = pressed.
      if (stableButtonState == LOW)
      {
        pedestrianRequest = true;
      }
    }
  }

  lastRawButtonState = rawButtonState;
}


// ============================================================
// SETUP
// ============================================================

void setup()
{
  // North
  pinMode(NORTH_RED, OUTPUT);
  pinMode(NORTH_YELLOW, OUTPUT);
  pinMode(NORTH_GREEN, OUTPUT);

  // South
  pinMode(SOUTH_RED, OUTPUT);
  pinMode(SOUTH_YELLOW, OUTPUT);
  pinMode(SOUTH_GREEN, OUTPUT);

  // East
  pinMode(EAST_RED, OUTPUT);
  pinMode(EAST_YELLOW, OUTPUT);
  pinMode(EAST_GREEN, OUTPUT);

  // West
  pinMode(WEST_RED, OUTPUT);
  pinMode(WEST_YELLOW, OUTPUT);
  pinMode(WEST_GREEN, OUTPUT);

  // Pedestrian LEDs
  pinMode(WALK_LED, OUTPUT);
  pinMode(DONT_WALK_LED, OUTPUT);

  // Pedestrian button
  pinMode(PED_BUTTON, INPUT_PULLUP);

  // Start safely with North/South green.
  setState(STATE_NS_GREEN);
}


// ============================================================
// MAIN LOOP
// ============================================================

void loop()
{
  // Check button continuously.
  checkPedestrianButton();

  unsigned long elapsedTime = millis() - stateStartTime;


  switch (currentState)
  {

    // --------------------------------------------------------
    // NORTH/SOUTH GREEN
    // --------------------------------------------------------

    case STATE_NS_GREEN:

      if (elapsedTime >= GREEN_TIME)
      {
        setState(STATE_NS_YELLOW);
      }

      break;


    // --------------------------------------------------------
    // NORTH/SOUTH YELLOW
    // --------------------------------------------------------

    case STATE_NS_YELLOW:

      if (elapsedTime >= YELLOW_TIME)
      {
        setState(STATE_ALL_RED_TO_EW);
      }

      break;


    // --------------------------------------------------------
    // ALL RED BEFORE EAST/WEST
    // --------------------------------------------------------

    case STATE_ALL_RED_TO_EW:

      if (elapsedTime >= ALL_RED_TIME)
      {
        if (pedestrianRequest)
        {
          setState(STATE_PED_WALK_TO_EW);
        }
        else
        {
          setState(STATE_EW_GREEN);
        }
      }

      break;


    // --------------------------------------------------------
    // PEDESTRIAN WALK
    // --------------------------------------------------------

    case STATE_PED_WALK_TO_EW:

      if (elapsedTime >= WALK_TIME)
      {
        setState(STATE_PED_DONT_WALK_TO_EW);
      }

      break;


    // --------------------------------------------------------
    // PEDESTRIAN DON'T WALK
    // --------------------------------------------------------

    case STATE_PED_DONT_WALK_TO_EW:

      if (elapsedTime >= DONT_WALK_TIME)
      {
        setState(STATE_EW_GREEN);
      }

      break;


    // --------------------------------------------------------
    // EAST/WEST GREEN
    // --------------------------------------------------------

    case STATE_EW_GREEN:

      if (elapsedTime >= GREEN_TIME)
      {
        setState(STATE_EW_YELLOW);
      }

      break;


    // --------------------------------------------------------
    // EAST/WEST YELLOW
    // --------------------------------------------------------

    case STATE_EW_YELLOW:

      if (elapsedTime >= YELLOW_TIME)
      {
        setState(STATE_ALL_RED_TO_NS);
      }

      break;


    // --------------------------------------------------------
    // ALL RED BEFORE NORTH/SOUTH
    // --------------------------------------------------------

    case STATE_ALL_RED_TO_NS:

      if (elapsedTime >= ALL_RED_TIME)
      {
        if (pedestrianRequest)
        {
          setState(STATE_PED_WALK_TO_NS);
        }
        else
        {
          setState(STATE_NS_GREEN);
        }
      }

      break;


    // --------------------------------------------------------
    // PEDESTRIAN WALK
    // --------------------------------------------------------

    case STATE_PED_WALK_TO_NS:

      if (elapsedTime >= WALK_TIME)
      {
        setState(STATE_PED_DONT_WALK_TO_NS);
      }

      break;


    // --------------------------------------------------------
    // PEDESTRIAN DON'T WALK
    // --------------------------------------------------------

    case STATE_PED_DONT_WALK_TO_NS:

      if (elapsedTime >= DONT_WALK_TIME)
      {
        setState(STATE_NS_GREEN);
      }

      break;
  }
}