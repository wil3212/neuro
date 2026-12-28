### Nothing done so far....


-- 27/12/2026 21:40 -- 
after a long time, this should start!

The idea with this project is to learn through reinventing the wheel, not to be useful for now.
Hence, instead of doing ourselves the favour of using things like pytorch, we'll just go with C...
Other tools might be used say, to visualize or deal with data, but the main engine should be on C, maybe C++?

Good luck!



* First commit: Create the basic structure based on linked lists;
It is a bit convoluted for now, it assumes layers are fixed (a number of layers, all with the same number of neurons), plus an arbirtrary sized input and output layers.
In order to compute it later need to respect the structure commited in initNetRandom()

inputs    | layer 1  | layer 2  |    ...   | layer n   | outputs
inputsDim | layerDim | layerDim | layerDim | layerDim  | outputsDim

* "first" is missleading as it works as the last added to the lists...
* so, calling addNode() repeatedly:
    Head -> Node1
    Head -> Node2 -> Node1
    Head -> Node3 -> Node2 -> Node1
    Head -> Node4 -> Node3 -> Node2 -> Node1

