#include "C:\Users\ryant\Desktop\Personal Projects\i2c communication\i2c.h"

const int xPin = A0;
const int yPin = A1;
const int zPin = A2;

const int pot_pin = A3;

void setup() {
  Serial.begin(115200);
  establish_slave(SLAVE_ADDR_1);
}

void loop() {
}

/* functions to collect data when called upon by i2c master */
int get_x() {
  int x = analogRead(xPin);
  return x;
}

int get_y() {
  int y = analogRead(yPin);
  return y;
}

int get_z() {
  int z = analogRead(zPin);
  return z;
}

int get_pot_angle() {
  int pot_angle = analogRead(pot_pin);
  int angle = map(pot_angle,0,1023,0,270);

  return angle;
}

void establish_slave(uint8_t slave_address) {
  Wire.begin(slave_address);
  //After Wire.begin(address), MUST register
  //request handler so slave knows what to do
  //when master requests data
  Wire.onRequest(data_request); 
}

/*a function in each sketch that handles transmitting data
not declared in header file because each uno has different
types of data and sizes of arrays they are working with
*/
void transmit_data(int data[4]) {

  //to send the data we must use Wire.write(), the write()
  //function expects uint8_t so lets fix the data type of our array

  //the value of angle is 0-270, the value of xyz is 0-1023
  //all values are currently ints, meaning they are 2 bytes

  //lets extract the first and second byte from each value and transmit
  // we can use value >> 8 to extract msbyte then & with 0xFF to remove signed bit
  // we can apply a mask to extract lsbyte by value & 0xFF

  for(int i = 0; i < 4; i++) {
    int curr_val = data[i];
    //extract msbyte
    uint8_t msbyte = (curr_val >> 8) & 0xFF;
    uint8_t lsbyte = curr_val & 0xFF;
    Wire.write(msbyte);
    Wire.write(lsbyte);
  }
}

void data_request() {
  //collect data from peripherals
  int data[4];

  int x = get_x();
  int y = get_y();
  int z = get_z();
  int angle = get_pot_angle();
  data[0] = x; data[1] = y; data[2] = z; data[3] = angle;

  transmit_data(data);

 // Wire.endTransmission(); begin/end transission is only used when master sending data to a slave
}
