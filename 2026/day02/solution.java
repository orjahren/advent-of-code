import java.util.Scanner;
import java.io.File;
import java.io.FileNotFoundException;
import java.util.Arrays;


class Solution {

    // TODO: Burde lage et opplegg for å precompute avstand mellom hvert tegn?  Og så bare slå opp i konstant tid
    private final static char[] sequence = new char[]{'r', 'o', 'y', 'g', 'b', 'v'};

    // TODO: Det finnes garra en lib-funksjon for dette?
    private int findFirstCharIndexAfterIndex(final char[] charArr, final char c, final int afterIdx) {
        int idx = afterIdx;
        // TODO: Vil man wrappe rundt her?
        while (idx++ < charArr.length)  {
           char candChar = charArr[idx];
           if (candChar == c) {
               return idx;
           }
        }
        // Poor man's wrap lul
        // TODO: Dette vil være en evig rekursjon hvis man spør om en char som ikke inngår i arrayet
        return findFirstCharIndexAfterIndex(charArr, c, -1);
    }

    // TODO: Dette kan optimaliseres mye :shrug:
    private int getDistFromAToB(final char currentChar, final char op) {
        // TODO: Hva hvis b kommer før a, this is fine?
        int startIndex = findFirstCharIndexAfterIndex(this.sequence, currentChar, -1);
        int endIndex = findFirstCharIndexAfterIndex(this.sequence, op, startIndex);

        // TODO: Hva hvis b kommer før a, this is fine?
        // TODO: abs automagi clutch?
        return endIndex - startIndex;
    }

    // TODO: Imlementer løsningen
    private int simulateProgramExecution(final char[] instructions) {
        System.out.println("Skal løse for følgende program:");
        System.out.println(Arrays.toString(instructions));

        int cumulativeDistanceMoved = 0;
        int currentPosInSequence = 0;

        // for (char op : instructions) {
        for (int i = 0; i < instructions.length - 1; i++) {
            final char currentChar = instructions[i];
            final char op = instructions[i + 1];

            // System.out.print(op);
            final int distFromCurrToNew = getDistFromAToB(currentChar, op);
            System.out.println(currentChar + " -> " + op + ": " + distFromCurrToNew);

            cumulativeDistanceMoved += distFromCurrToNew;
        }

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
