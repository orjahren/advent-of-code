import java.util.Scanner;
import java.io.File;
import java.io.FileNotFoundException;
import java.util.Arrays;


class Solution {

    // TODO: Det finnes garra en lib-funksjon for dette?
    private int findFirstCharIndexAfterIndex(final char[] charArr, char c, int afterIdx) {
        int idx = afterIdx;
        // TODO: Vil man wrappe rundt her?
        while (idx++ < charArr.length)  {
           char candChar = charArr[idx];
           if (candChar == c) {
               return idx;
           }
        }
        return -1;
    }

    // TODO: Implementer løsningen
    private int simulateProgramExecution(final char[] instructions) {
        System.out.println("Skal løse for følgende program:");
        System.out.println(Arrays.toString(instructions));

        // int instructionCounter = 0; // TODO: Denne burde finne første `r`-entry?
        int instructionCounter = findFirstCharIndexAfterIndex(instructions, 'r', -1);

        int cumulativeDistanceMoved = 0;

        boolean done = false;
        do {

            final char op = instructions[instructionCounter];
            System.out.print(op);

            final int distFromCurrToNew = -1;

            cumulativeDistanceMoved += distFromCurrToNew;



            // Sette instrucitonCounter til der man havner etter man har gått?
            // Dette vil også avklare/løse spm om wrapping
            // Og "done" kan utledes fra at IC==-1?


            //
            // -------------

            instructionCounter++;
            instructionCounter %= instructions.length; // TODO: Man vil wrappe yes?

            done = instructionCounter > 10;

        } while (!done);

        System.out.println("");


        return cumulativeDistanceMoved;
    }

    private String getInputByFileName(String fileName) throws FileNotFoundException {
        final File file = new File(fileName);
        final Scanner scanner = new Scanner(file);
        final String input = scanner.nextLine();
        scanner.close();
        // file.close(); // TODO: Finnes denne metoden?
        return input;

    }


    public int solve(String inputFileName) throws FileNotFoundException {
        final String input = getInputByFileName(inputFileName);
        System.out.println("Input: " + input);

        final var instructions = input.toCharArray();

        return simulateProgramExecution(instructions);
    }

    public static void main(String[] args) {
        System.out.println("AoC y26 d2");
        final Solution solver = new Solution();
        // final String[] fileNames = new String[]{"example", "input"};
        final String[] fileNames = new String[]{"example"};
        // final String[] fileNames = new String[]{"input"};
        for(final String fileName : fileNames) {
            // TODO: Er dette mønsteret bra?
            try {
                final int ans = solver.solve(fileName);
                System.out.println("Answer: " + ans);
            } catch (FileNotFoundException e) {
                System.out.println("Kunne ikke finne fil ved navn " + fileName);
                e.printStackTrace();

            }
        }
    }
}
