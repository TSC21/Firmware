/** px4_main() under a name that dlsym() finds (prototype) */
int px4_main(int argc, char **argv);

extern "C" __attribute__((visibility("default"))) int px4_run(int argc, char **argv)
{
	return px4_main(argc, argv);
}
