# Problem #1 – The Kitchen Routing System

The solution provides a multi-thread safe dynamic library to create restaurant orders. 

## Project Structure

- **KitchenRoutingLib**  
  A dynamic library (`.dll`) that handles kitchen product management and routing logic. It provides methods to create orders, pop a product and return products from order queue. 

- **KitchenRoutingSystemApp**  
  A simple console application (`KitchenRoutingSystemApp.exe`) that links against the dynamic library. It tests the functionality from the dynamic library running some threads - random Orders are generated.

## Technical Overview

- C++
- Windows platform
- **No external dependency.**

## How to Run

1. Build the solution in **Release** or **Debug** mode via Visual Studio.
2. Make sure `KitchenRoutingLib.dll` is in the same folder as `KitchenRoutingSystemApp.exe` (automatically handled by the project output settings).
3. Run the application:

   ```cmd
   KitchenRoutingSystemApp.exe
