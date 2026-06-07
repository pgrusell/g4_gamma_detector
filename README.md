# Gamma Detector Simulation

This is a simple simulation template to simulate the response of two gamma detectors based on CsI(Tl) with dimensions of 10 cm x 10 cm x 10 cm and 10 cm x 2 cm x 2 cm and separated by 5 cm with a teflon coating. Between the detector a 60-Co source has been placed.

## How to

The process to use this code is the following:

0) Install and run the config.sh file of any R3BRoot installation.
1) Use the macro `geo/geometry.C` to generate the detector's geometry. Modify the materials, shapes, dimensions, number of detectors... But it is very importante to keep the same structure so R3BCalifa can read it and generate all the detector response.
2) Use the macro `run_sim.C`. This is the steering macro that will take the generator, in this case a 60-Co source, with the corresponding energy levels (modify accordingly for other sources). Moreover, a digitizer is also used to properly simulate the detector response (non-uniformity, resolution...).
3) To visualize the event by event response use `eventDisplay.C`.
4) All the results are in the file `results/simu.root`.

## Analysis

As an expample of what we can get:

```bash
root -l simu.root
evt->Draw("CalifaCrystalCalData.fCrystalId")
```

<img width="1370" height="940" alt="crystalId" src="https://github.com/user-attachments/assets/9cf18ecc-9331-4064-b857-1420c9a9a8cf" />

Here it's shown the crystal identifyiers (automatically calculated from the geometry macro).

```bash
evt->Draw("CalifaCrystalCalData.fEnergy", "CalifaCrystalCalData.fCrystalId==1")
```

<img width="685" height="470" alt="image" src="https://github.com/user-attachments/assets/669b0c43-9eb6-4723-ae5b-491666f26ecf" />

Here it's shown the energy deposited in the crystal 1.
