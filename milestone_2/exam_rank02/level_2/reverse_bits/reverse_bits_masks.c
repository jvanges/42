unsigned char	reverse_bits(unsigned char o)
{
	o = (o & 0xF0) >> 4 | (o & 0x0F) << 4;
	o = (o & 0xCC) >> 2 | (o & 0x33) << 2;
	o = (o & 0xAA) >> 1 | (o & 0x55) << 1;
	return (o);
}
