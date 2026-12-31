int __signbitd(double x) {
    return (*(int*)&x) & 0x80000000;
}

int __fpclassifyd(double x) {
    switch ((*(int*)&x) & 0x7FF00000) {
    case 0x7FF00000:
        if (((*(int*)&x) & 0x000FFFFF) || (((int*)&x)[1] & 0xFFFFFFFF)) {
            return 1;
        } else {
            return 2;
        }
        break;
    case 0:
        if (((*(int*)&x) & 0x000FFFFF) || (((int*)&x)[1] & 0xFFFFFFFF)) {
            return 5;
        } else {
            return 3;
        }
        break;
    }
    return 4;
}
