SAMPLE_TEST_INPUT_DIR=./sample/input
SAMPLE_TEST_EXPECTED_DIR=./sample/expected
SAMPLE_TEST_OUTPUT_DIR=./sample/output

BUILD_DIR=./build
UNION_FIND_APP=$BUILD_DIR/union-find-app
BINARY_HEAP_APP=$BUILD_DIR/binary-heap-app
REGION_APP=$BUILD_DIR/region-agglomeration-app

if [[ -d $SAMPLE_TEST_OUTPUT_DIR ]]
then
    rm -rf $SAMPLE_TEST_OUTPUT_DIR
fi

mkdir -p $SAMPLE_TEST_OUTPUT_DIR

NUM_UNION_FIND_TESTS=$(ls $SAMPLE_TEST_INPUT_DIR/union_find*.txt | wc -l)
NUM_BINARY_HEAP_TESTS=$(ls $SAMPLE_TEST_INPUT_DIR/binary_heap*.txt | wc -l)
NUM_REGION_TESTS=$(ls $SAMPLE_TEST_INPUT_DIR/region_agglomeration*.txt | wc -l)

NUM_PASSED_BINARY_HEAP_TESTS=0
if [ -f $BINARY_HEAP_APP ]; then
  for test in $SAMPLE_TEST_INPUT_DIR/binary_heap*.txt; do
    TESTNAME=$(basename $test)
    $BINARY_HEAP_APP < $SAMPLE_TEST_INPUT_DIR/$TESTNAME > $SAMPLE_TEST_OUTPUT_DIR/$TESTNAME
  
    # Get differences between outputs
    diff -ZB $SAMPLE_TEST_OUTPUT_DIR/$TESTNAME $SAMPLE_TEST_EXPECTED_DIR/$TESTNAME >/dev/null 2>&1
    status=$?
    if [ "$status" == "0" ]; then
      NUM_PASSED_BINARY_HEAP_TESTS=$(( NUM_PASSED_BINARY_HEAP_TESTS + 1 ))
      echo "Passed test $TESTNAME"
    else
      echo "Failed test $TESTNAME"
    fi
  done
fi

NUM_PASSED_UNION_FIND_TESTS=0
if [ -f $UNION_FIND_APP ]; then
  for test in $SAMPLE_TEST_INPUT_DIR/union_find*.txt; do
    TESTNAME=$(basename $test)
    $UNION_FIND_APP < $SAMPLE_TEST_INPUT_DIR/$TESTNAME > $SAMPLE_TEST_OUTPUT_DIR/$TESTNAME
  
    # Get differences between outputs
    diff -ZB $SAMPLE_TEST_OUTPUT_DIR/$TESTNAME $SAMPLE_TEST_EXPECTED_DIR/$TESTNAME >/dev/null 2>&1
    status=$?
    if [ "$status" == "0" ]; then
      NUM_PASSED_UNION_FIND_TESTS=$(( NUM_PASSED_UNION_FIND_TESTS + 1 ))
      echo "Passed test $TESTNAME"
    else
      echo "Failed test $TESTNAME"
    fi
  done
fi

NUM_PASSED_REGION_TESTS=0
if [ -f $REGION_APP ]; then
  for test in $SAMPLE_TEST_INPUT_DIR/region_agglomeration*.txt; do
    TESTNAME=$(basename $test)
    $REGION_APP < $SAMPLE_TEST_INPUT_DIR/$TESTNAME > $SAMPLE_TEST_OUTPUT_DIR/$TESTNAME
  
    # Get differences between outputs
    diff -ZB $SAMPLE_TEST_OUTPUT_DIR/$TESTNAME $SAMPLE_TEST_EXPECTED_DIR/$TESTNAME >/dev/null 2>&1
    status=$?
    if [ "$status" == "0" ]; then
      NUM_PASSED_REGION_TESTS=$(( NUM_PASSED_REGION_TESTS + 1 ))
      echo "Passed test $TESTNAME"
    else
      echo "Failed test $TESTNAME"
    fi
  done
fi

echo
echo ==================================================
echo "Part 1: binary heap"
echo "Passed $NUM_PASSED_BINARY_HEAP_TESTS / $NUM_BINARY_HEAP_TESTS tests"
echo ==================================================
echo "Part 2: union find"
echo "Passed $NUM_PASSED_UNION_FIND_TESTS / $NUM_UNION_FIND_TESTS tests"
echo ==================================================
echo "Part 3: region agglomeration"
echo "Passed $NUM_PASSED_REGION_TESTS / $NUM_REGION_TESTS tests"
echo ==================================================
echo