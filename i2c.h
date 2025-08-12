#ifndef i2c
#define i2c

#include <Wire.h>

/*what does every board need to do?
the basics of i2c communication require that we:
  1. give each slave a unique address
  2. a function to initialize slave
  3. a function to handle requests from master
  4. a function to send data after a request
  5. a function to end transmission after data has been sent
*/


//macros for slave addessses
#define SLAVE_ADDR_1 8
#define SLAVE_ADDR_2 9
#define SLAVE_ADDR_3 10

#define DS3231_ADDRESS 0x68 
//have to use this address for DS3231 module
//bc address set by the manufacturer

//use uint8 here to ensure positive value passed in
void establish_slave(uint8_t slave_address);

//this function will be implemented differently
//in each file because arduinos are handling
//different types/amounts of data
void data_request();


#endif