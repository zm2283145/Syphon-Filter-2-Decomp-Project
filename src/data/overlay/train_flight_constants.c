typedef struct { int x, y, z, pad; } TrainVector;
typedef struct { TrainVector point, normal; } TrainPlane;
const TrainPlane trainZeroPlane = {{0, 0, 0, 0}, {0, 0, 0, 0}};
const int mTrainShakeParams_28[4] = {2, 0, 2, 0};
const int trainHeliBias[4] = {1048576, 0, 0, 0};
const int trainHeliFacing[4] = {-4033, 0, -711, 0};
