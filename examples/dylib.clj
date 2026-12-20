
(def lib (dylib/load "./examples/example_lib"))

(println "pi_value =" (dylib/var-float lib "pi_value"))

(def fn1 (dylib/func lib "print_hello_world" "() -> void"))
(def fn2 (dylib/func lib "hello_world" "() -> *char"))

(dylib/call fn1)

(def s (dylib/call-string fn2))
(println s)