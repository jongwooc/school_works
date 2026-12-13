from . import ModelBuilder

# make fire module. inplanes -conv squeeze_planes -conv expand1x1_planes, conv expand1x1_planes -concat -output
def Fire(mb, x, inplanes, squeeze_planes, expand1x1_planes, expand3x3_planes):
    squeeze = mb.Conv(x, inplanes, squeeze_planes, k = 1)
    expand1x1 = mb.Conv(squeeze, squeeze_planes, expand1x1_planes, k = 1)
    expand3x3 = mb.Conv(squeeze,squeeze_planes, expand3x3_planes, k = 3, pad = 1)
    output = mb.Concat([expand1x1,expand3x3])
    return output


def squeezenet11(input_size=227, num_classes = 1000, softmax = False):
    mb = ModelBuilder("SqueezeNet11_{}".format(input_size))
    input_shape = (1, 3, input_size, input_size)
    x = mb.set_input_tensor(tensor_shape = input_shape)
    Conv_1 = mb.Conv(x, 3, 64, k = 3, stride = 2)
    MaxPool_1 = mb.MaxPool(Conv_1, k = 3, stride = 2, pad = (0,1,0,1))
    Fire_1 = Fire(mb, MaxPool_1, 64, 16, 64, 64)
    Fire_2 = Fire(mb, Fire_1, 128, 16, 64, 64)
    MaxPool_2 = mb.MaxPool(Fire_2, k = 3, stride = 2, pad = (0,1,0,1))
    Fire_3 = Fire(mb, MaxPool_2, 128, 32, 128, 128)
    Fire_4 = Fire(mb, Fire_3, 256, 32, 128, 128)
    MaxPool_3 = mb.MaxPool(Fire_4, k = 3, stride = 2, pad = (0,1,0,1))
    Fire_5 = Fire(mb, MaxPool_3, 256, 48, 192, 192)
    Fire_6 = Fire(mb, Fire_5, 384, 48, 192, 192)
    Fire_7 = Fire(mb, Fire_6, 384, 64, 256, 256)
    Fire_8 = Fire(mb, Fire_7, 512, 64, 256, 256)
    # Final convolution is initialized differently from the rest
    final_conv = mb.Conv(Fire_8, 512, num_classes, k = 3)
    GlobalPool_1 = mb.GlobalPool(final_conv)
    fc = mb.FC(GlobalPool_1, num_classes, num_classes)
    
    if softmax:
        temp = mb.Softmax(fc)
    return mb
