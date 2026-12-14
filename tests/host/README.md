# Host regression

These checks compile the published C sources with a host compiler and
AddressSanitizer. They are source validation. They do not execute iGame
on ApolloOS.

```sh
make -C tests/host run
make -C tests/host before
```

`run` must print `failed=0` and exit 0. A tooltype list or WHDLoad argument
that does not fit returns failure and does not call `Execute`. The same
failure is also driven through `launchSlave`: play statistics stay unchanged.
A list of more than 256 tokens that still fits in the 1024-byte tooltype
collection is split without a fixed table.

`before` rebuilds the old `sprintf` into the split token. AddressSanitizer
must abort that program, so the target succeeds only when the process
exits non-zero.
