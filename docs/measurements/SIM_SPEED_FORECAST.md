# Will this game slow down? The maths of the lobby's forecast

The lobby shows for each player whether the game being set up is likely to run below full speed on their computer, how far below and from which minute (issue [#779](https://github.com/Draiget/scfa-re/issues/779)). The article describes how that is computed, how it was tested and what is still open:

- [English edition (PDF)](SIM_SPEED_FORECAST_EN.pdf)
- [Russian edition (PDF)](SIM_SPEED_FORECAST_RU.pdf)

In short:

- Each computer measures once how long a beat of the simulation takes with a growing number of units. The lobby sends that small curve instead of a single score.
- The forecast compares the setup with 65 recorded games and scales their beat times to each computer. A game slows down when 100 beats in a row take longer than the speed allows.
- The first answer comes from a compact form of those games. Where that form can't decide, the program reads the original beats, so the decision is the same as with the full data. `ui_SimSpeedCompact` in [the switches](../reference/SWITCHES.md) turns the form off.
- Forecasts that would read the running match are described as well. They are experiments and not part of the game. None of them is shown to state its chances within 5 percentage points in every range. A test on matches nobody has read yet is planned in writing and has not been run.

Limits to keep in mind:

- Almost all slowdowns in the study come from recorded games whose beat times were multiplied, because the test computers were too fast to slow down. How often the forecast is wrong on real slow computers is not known yet.
- Only a few computers were measured, two of them servers. Results on other hardware may differ.
