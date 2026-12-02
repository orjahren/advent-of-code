import java.util.Scanner;
import java.io.File;
import java.io.FileNotFoundException;

class Solution {

    public static void main(String[] args) {
        System.out.println("AoC y26 d2");
        final Solution solver = new Solution();
        // final String[] fileNames = new String[]{"example", "input"};
        final String[] fileNames = new String[]{"example"};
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

    private String getInputByFileName(String fileName) throws FileNotFoundException {
        final File file = new File(fileName);
        final Scanner scanner = new Scanner(file);
        final String input = scanner.nextLine();
        scanner.close();
        // file.close(); // TODO: Finnes denne metoden?
        return input;

    }

    // TODO: Implementer løsningen
    public int solve(String inputFileName) throws FileNotFoundException {
        final String input = getInputByFileName(inputFileName);
        System.out.println("Input: " + input);


        return -1;

    }

}
