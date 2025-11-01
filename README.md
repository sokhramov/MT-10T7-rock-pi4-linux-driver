# Simple LCD linux driver for Rock Pi4

LCD model is MT-10T7

## Pinout


| **Rock Pi4 pin** | **MT-10T7 pin** |
| :--------------- | :-------------- |
| 148              | A0              |
| 147              | ^WR2            |
| 131              | WR1             |
| 154              | DB3             |
| 156              | DB2             |
| 157              | DB1             |
| 42               | DB0             |

## API

This version of driver works only with ASCII numbers and letters.

To display items, write data array of chars length 10 into the driver.

To read current state, use function read.


## Build

To make the driver, call make command.

```
make
```
