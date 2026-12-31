# Lists
Various data structures in C.

These data structures were originally implemented as part of my RTOS (LwO) but
I decided to put them in a separate repository, because they are quite generic
and could be used anytime a list is needed.

They are used as priority queues in the LwO RTOS, so they might lack some
features needed for other purposes.

They are made for embedded systems but will work on any system. The
code aims to be highly portable and uses only standard C99. The only target
dependent parts are in lwl_port.h.

## Porting
The lwl_port.h file is not part of the library. It must be added by the project
that uses the library. Copy include/lwl/lwl_port_example.h to your project,
rename the copy to lwl_port.h and add its directory to the include path. With
CMake:

```cmake
target_include_directories(lwl PUBLIC <directory of lwl_port.h>)
```

The example works as is with many common targets. The file must define the
following and can be modified to suit other targets:

| Name                    | Description                                       |
|-------------------------|---------------------------------------------------|
| lwl__portAssert()       | Macro used for assertions.                        |
| LWL_PORT_NODE_ALIGNMENT | Minimum alignment of list nodes in bytes.         |
| lwl__portClz16()        | Counts leading zeroes of a non-zero 16-bit value. |
